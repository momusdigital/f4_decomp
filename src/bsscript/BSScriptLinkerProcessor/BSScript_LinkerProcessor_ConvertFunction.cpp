#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <utility>
#include <new>
#include "types/ScrapHeap.h"


namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    BSStringPool::Entry* pData;
};

// the allocator: the thread's scrap heap
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount) { return (T*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiCount * sizeof(T), 8); }
};

// std::_Func_base of signature F
template <class F>
class __declspec(novtable) ScrapFunctionImplBase
{
public:
    virtual ScrapFunctionImplBase* _Copy(void* apWhere);
    virtual ScrapFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call();
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    ScrapFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// BSTThreadScrapFunction<F>: a std::function on the thread's scrap heap
template <class F>
class BSTThreadScrapFunction
{
public:
    typedef ScrapFunctionImplBase<F> ImplBase;

    template <class _Fx>
    BSTThreadScrapFunction(_Fx _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    ~BSTThreadScrapFunction() { _Tidy(); }

    template <class _Fty, class _Alloc>
    void _Reset_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        _Do_alloc(std::forward<_Fty>(_Val), _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        typedef typename std::decay<_Fty>::type::Impl _Myimpl;
        void* _Vptr = 0;
        _Myimpl* _Ptr = 0;
        if (sizeof(_Myimpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val));
        }
        else
        {
            BSTThreadScrapSTLAllocator<_Myimpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val), _Al);
        }
        _Impl = _Ptr;
    }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ImplBase* _Impl;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& arRhs) const { return pPtr != arRhs.pPtr; }

        T* pPtr;
    };

    iterator begin() const { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() const { return iterator(size == 0 ? 0 : (T*)data + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class K, class V>
class BSTScrapHashMap;

namespace BSScript
{
    class TypeInfo;
    class IFunction;
    class ErrorLogger;
    class IVirtualMachine;

    namespace IFunctionTypes
    {
        enum FunctionType
        {
        };
    }

    namespace UnlinkedTypes
    {
        // the line numbers of one function
        struct FunctionDebugInfo
        {
            uint32_t eFunctionType;                 // +0x00
            BSFixedString sObjectName;              // +0x08
            BSFixedString sStateName;               // +0x10
            BSFixedString sFunctionName;            // +0x18
            BSScrapArray<uint32_t> LineNumbersA;    // +0x20
        };

        struct PropertyGroupInfo;
        struct StructOrderInfo;

        struct DebugInfo
        {
            int64_t ModificationTime;                       // +0x00
            BSScrapArray<FunctionDebugInfo*> FunctionInfoA;    // +0x08
            BSScrapArray<PropertyGroupInfo*> PropertyGroupsA;  // +0x28
            BSScrapArray<StructOrderInfo*> StructOrdersA;      // +0x48
        };

        class Function
        {
        public:
            bool ConvertFunction(const BSFixedString& asSourceFilename, const BSFixedString& asObjectName, const BSFixedString& asStateName, const BSFixedString& asName,
                                 const BSTScrapHashMap<BSFixedString, uint32_t>* apMemberVariableLookup, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& aTypeLookup,
                                 BSScrapArray<uint32_t>* apLineNumbers, ErrorLogger& arErrorHandler, BSTSmartPointer<IFunction>& apFuncOut);

            BSFixedString sReturnType;      // +0x00
            BSFixedString sDocString;       // +0x08
            bool bNative;                   // +0x10
            bool bStatic;                   // +0x11
            uint32_t eFunctionType;         // +0x14
            uint32_t uiUserFlags;           // +0x18
        };

        struct Object
        {
            BSFixedString sSourceFilename;  // +0x00
            int64_t CompilationTime;        // +0x08
            BSFixedString sUsername;        // +0x10
            BSFixedString sComputerName;    // +0x18
            bool bHasDebugInfo;             // +0x20
            DebugInfo ObjDebugInfo;         // +0x28
            uint64_t uiUserFlagInfo90;      // +0x90
            uint64_t uiUserFlagInfo98;      // +0x98
            uint64_t uiUserFlagInfoA0;      // +0xa0
            uint64_t uiUserFlagInfoA8;      // +0xa8
            uint64_t uiUserFlagInfoB0;      // +0xb0
            uint64_t uiUserFlagInfoB8;      // +0xb8
            BSFixedString sName;            // +0xc0
        };
    }

    class LinkerProcessor
    {
    public:
        virtual ~LinkerProcessor();

    protected:
        bool ConvertFunction(const UnlinkedTypes::Object& aUnlinkedClass, UnlinkedTypes::Function& aFunction, const BSFixedString& asName, const BSFixedString& asStateName,
                             const BSTScrapHashMap<BSFixedString, uint32_t>* apMemberVariableLookup, BSTSmartPointer<IFunction>& apFuncOut);

        IVirtualMachine* pVM;           // +0x08
        ErrorLogger& rErrorHandler;     // +0x10
    };
}

// vftable of the _Func_impl holding ConvertFunction's type lookup lambda
extern const void* const std_Func_impl_vftable_lambda_ba854661[];

struct TypeLookupLambdaImpl;

// looks a type name up for the linker
struct TypeLookupLambda
{
    typedef TypeLookupLambdaImpl Impl;

    explicit TypeLookupLambda(BSScript::LinkerProcessor* apThis) : pThis(apThis) {}

    BSScript::LinkerProcessor* pThis;
};

struct __declspec(novtable) TypeLookupLambdaImpl : public ScrapFunctionImplBase<bool(const BSFixedString&, BSScript::TypeInfo&)>
{
    TypeLookupLambdaImpl(const TypeLookupLambda& arLambda, const BSTThreadScrapSTLAllocator<TypeLookupLambdaImpl>& arAllocator = BSTThreadScrapSTLAllocator<TypeLookupLambdaImpl>())
        : ScrapFunctionImplBase<bool(const BSFixedString&, BSScript::TypeInfo&)>(std_Func_impl_vftable_lambda_ba854661), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    // std::_Callable_obj: the wrapper around the stored lambda
    struct Callable
    {
        Callable(const TypeLookupLambda& arLambda) : kObject(arLambda) {}

        TypeLookupLambda kObject;
    } kLambda;
    BSTThreadScrapSTLAllocator<TypeLookupLambdaImpl> kAllocator;
};

// src: PC_PDB_2019 0x14279b4e0
bool BSScript::LinkerProcessor::ConvertFunction(const UnlinkedTypes::Object& aUnlinkedClass, UnlinkedTypes::Function& aFunction, const BSFixedString& asName, const BSFixedString& asStateName,
                                                const BSTScrapHashMap<BSFixedString, uint32_t>* apMemberVariableLookup, BSTSmartPointer<IFunction>& apFuncOut)
{
    BSScrapArray<uint32_t>* pLineNumbers = 0;
    if (aUnlinkedClass.bHasDebugInfo)
    {
        for (UnlinkedTypes::FunctionDebugInfo* pInfo : aUnlinkedClass.ObjDebugInfo.FunctionInfoA)
        {
            if (pInfo->sObjectName == aUnlinkedClass.sName && pInfo->sStateName == asStateName && pInfo->sFunctionName == asName && pInfo->eFunctionType == aFunction.eFunctionType)
            {
                pLineNumbers = &pInfo->LineNumbersA;
                break;
            }
        }
    }
    return aFunction.ConvertFunction(aUnlinkedClass.sSourceFilename, aUnlinkedClass.sName, asStateName, asName, apMemberVariableLookup,
                                     BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>(TypeLookupLambda(this)), pLineNumbers, rErrorHandler, apFuncOut);
}
