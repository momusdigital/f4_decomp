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

    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool abFlag) const;

    };
}

// GetMOTD's lambda: captures the result and the out-parameter by reference
struct MOTDLambda
{
    MOTDLambda(BSPlatform::BNetResult& aeresult, BSStringT<char, -1, DynamicMemoryManagementPol>& arOut) : eresult(aeresult), arMessageOut(arOut) {}

    BSPlatform::BNetResult& eresult;
    BSStringT<char, -1, DynamicMemoryManagementPol>& arMessageOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const char*>
class __declspec(novtable) MOTDFunctionImplBase
{
public:
    virtual MOTDFunctionImplBase* _Copy(void* apWhere);
    virtual MOTDFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const char* apMessage);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    MOTDFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetMOTD's lambda
extern const void* const std_Func_impl_vftable_lambda_b868380e[];

// the allocator of the _Func_impl: the game's operator new
struct MOTDLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetMOTD's lambda
class __declspec(novtable) MOTDLambdaImpl : public MOTDFunctionImplBase
{
public:
    MOTDLambdaImpl(const MOTDLambda& arLambda, const MOTDLambdaAllocator& arAllocator)
        : MOTDFunctionImplBase(std_Func_impl_vftable_lambda_b868380e), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    MOTDLambda kLambda;
    MOTDLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const char*>: storage of the std::function
class MOTDFuncClass
{
public:
    ~MOTDFuncClass() { _Tidy(); }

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
    MOTDFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const char*)> : public MOTDFuncClass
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
            MOTDLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) MOTDLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCoreServicesManager
    {
    public:
        BNetResult GetMOTD(BSStringT<char, -1, DynamicMemoryManagementPol>& arMessageOut);
        uint64_t GetMOTDAsync(std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> aCallback);

        BNetResult GetMOTDCached(BSStringT<char, -1, DynamicMemoryManagementPol>& arMessageOut) const;

        BSBethesdaPlatform* pParent;                                          // +0x00
        int iMotdProductId;                                                   // +0x08
        BSStringT<char, -1, DynamicMemoryManagementPol> sCachedMotdMessage;   // +0x10
    };
}

// src: PC_PDB_2019 0x1425da160
BSPlatform::BNetResult BSPlatform::BSCoreServicesManager::GetMOTD(BSStringT<char, -1, DynamicMemoryManagementPol>& arMessageOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arMessageOut.Set(str_empty);
    if (pParent && pParent->bFlag0A)
    {
        if (!sCachedMotdMessage.QLength())
        {
            const uint64_t uiRequestID = GetMOTDAsync(MOTDLambda(eresult, arMessageOut));
            if (uiRequestID != (uint64_t)-1)
            {
                pParent->FlushRequest(uiRequestID);
                return eresult;
            }
            return static_cast<BNetResult>(2);
        }
        return GetMOTDCached(arMessageOut);
    }
    return static_cast<BNetResult>(6);
}
