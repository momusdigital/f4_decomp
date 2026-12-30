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

    class BSCreation;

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

// CreateCreation's lambda: captures the result and the out-parameter by reference
struct CreateCreationLambda
{
    CreateCreationLambda(BSPlatform::BNetResult& aeresult, BSStringT<char, -1, DynamicMemoryManagementPol>& arOut) : eresult(aeresult), arContentIdOut(arOut) {}

    BSPlatform::BNetResult& eresult;
    BSStringT<char, -1, DynamicMemoryManagementPol>& arContentIdOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const char*>
class __declspec(novtable) CreateCreationFunctionImplBase
{
public:
    virtual CreateCreationFunctionImplBase* _Copy(void* apWhere);
    virtual CreateCreationFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const char* apContentId);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    CreateCreationFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding CreateCreation's lambda
extern const void* const std_Func_impl_vftable_lambda_5e1d7808[];

// the allocator of the _Func_impl: the game's operator new
struct CreateCreationLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding CreateCreation's lambda
class __declspec(novtable) CreateCreationLambdaImpl : public CreateCreationFunctionImplBase
{
public:
    CreateCreationLambdaImpl(const CreateCreationLambda& arLambda, const CreateCreationLambdaAllocator& arAllocator)
        : CreateCreationFunctionImplBase(std_Func_impl_vftable_lambda_5e1d7808), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    CreateCreationLambda kLambda;
    CreateCreationLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const char*>: storage of the std::function
class CreateCreationFuncClass
{
public:
    ~CreateCreationFuncClass() { _Tidy(); }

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
    CreateCreationFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const char*)> : public CreateCreationFuncClass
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
            CreateCreationLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) CreateCreationLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        BNetResult CreateCreation(const BSCreation& arCreation, BSStringT<char, -1, DynamicMemoryManagementPol>& arContentIdOut);
        uint64_t CreateCreationAsync(const BSCreation& arCreation, std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> aCallback);

        BSBethesdaPlatform* pParent;              // +0x00
        BSBNetAccountManager* pAccountManager;    // +0x08
    };
}

// src: PC_PDB_2019 0x1425c7560
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::CreateCreation(const BSPlatform::BSCreation& arCreation, BSStringT<char, -1, DynamicMemoryManagementPol>& arContentIdOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arContentIdOut.Set(str_empty);
    if (pParent && pParent->bFlag0A && pAccountManager && pAccountManager->IsLoggedIn(true))
    {
        const uint64_t uiRequestID = CreateCreationAsync(arCreation, CreateCreationLambda(eresult, arContentIdOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(7);
}
