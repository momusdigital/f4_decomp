#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <new>

// src: PDB 1.10.155 0x1425ca2b0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the destructor, Clear with its parameter, QSize)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform
{
// src: PDB 1.10.155 (enumeration BSPlatform::BNetResult: the enumerator the code compares against)
enum BNetResult
{
    BNET_SUCCESS = 0
};

class BSCreationClubManager;
class BSBethesdaPlatform;
class BSBNetAccountManager;

// src: PDB 1.10.155 (class BSPlatform::BSCreation: the destructor, the size, 0x108)
class BSCreation
{
public:
    ~BSCreation();

    unsigned char unknown000[0x108];
};
}

// The allocation helper instance for the inner closure, named by its placeholder because the shared map has no name for it.
void std_Func_class_Do_alloc_lambda_0fb5607c(void* apDest, void* apVal, void* apAllocator);

namespace std
{
// src: PDB 1.10.155 (class template std::function for this signature: the base, the constructors, the assignment and the conversion, written as the library writes them; the templated constructor delegates to the allocation helper above because its instance has no map name)
template <>
class function<void __cdecl(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)>
    : public _Get_function_impl<void __cdecl(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)>::type
{
public:
    typedef function<void __cdecl(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)> _Myt;
    typedef _Get_function_impl<void __cdecl(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator>&)>::type _Mybase;

    function() { this->_Reset(); }
    function(const _Myt& _Right) { this->_Reset((const _Mybase&)_Right); }
    function(_Myt&& _Right) { this->_Resetm(std::forward<_Myt>(_Right)); }

    template<class _Fx>
    function(_Fx&& _Func)
    {
        allocator<_Mybase> _Ax;
        ::std_Func_class_Do_alloc_lambda_0fb5607c(this, &_Func, &_Ax);
    }

    _Myt& operator=(const _Myt& _Right)
    {
        if (this != &_Right)
        {
            this->_Tidy();
            this->_Reset((const _Mybase&)_Right);
        }
        return (*this);
    }

    operator bool() const { return !this->_Empty(); }
};
}

namespace BSPlatform
{
typedef std::function<void __cdecl(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> CreationCallback;

// src: PDB 1.10.155 (class BSPlatform::BSCreationClubManager: the members, the constructor, the destructor, the method, the size, 0x28)
class BSCreationClubManager
{
public:
    BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);
    ~BSCreationClubManager();

    unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationCallback aCallback);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned char unknown010[0x18];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because only placeholder names bind for the call.
// src: PDB 1.10.155 (the lambda inside the outer lambda: its constructor, its captures in their order and its call operator, the size, 0x28)
class lambda_0fb5607cc13ade26aa5aae69ef117f05
{
public:
    lambda_0fb5607cc13ade26aa5aae69ef117f05(const CreationCallback& aaCallback, const unsigned __int64& auiOriginalRequestId)
        : aCallback(aaCallback), auiOriginalRequestId(auiOriginalRequestId) {}
    void operator()(BNetResult aeResult, unsigned __int64 auiRequestId, const BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationList) const;

    CreationCallback aCallback;
    unsigned __int64 auiOriginalRequestId;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because only placeholder names bind for the call.
// src: PDB 1.10.155 (the lambda inside GetBundleChildCreationsAsync: its captures in their order and its call operator, the size, 0x28)
class lambda_f0b55f18912cae1fd1caa24112611e2d
{
public:
    void operator()(BNetResult aeResult, unsigned __int64 auiOriginalRequestId, const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList) const;

    BSCreationClubManager* __this;
    CreationCallback aCallback;
};
}

// src: PDB 1.10.155 0x1425ca2b0
void BSPlatform::lambda_f0b55f18912cae1fd1caa24112611e2d::operator()(BNetResult aeResult, unsigned __int64 auiOriginalRequestId, const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList) const
{
    if (aeResult == BNET_SUCCESS && arEntitlementIdList.QSize() != 0)
    {
        __this->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, lambda_0fb5607cc13ade26aa5aae69ef117f05(aCallback, auiOriginalRequestId));
    }
    else if (aCallback)
    {
        aCallback(aeResult, auiOriginalRequestId, BSTArray<BSCreation, BSTArrayHeapAllocator>());
    }
}
