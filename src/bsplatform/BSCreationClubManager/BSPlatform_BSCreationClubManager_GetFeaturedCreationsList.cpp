#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"

extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);

inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<int>(size), 0, 0);
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);
};

namespace BSPlatform
{
    class BSCreation;

    enum BNetResult
    {
        RequestRejected = 2,
        RequestIncomplete = 4,
        LoginRequired = 7
    };

    class BSBethesdaPlatform
    {
    public:
        uint8_t pad0[0xa];
        bool initialized;
    };

    class BSBNetAccountManager;

    typedef BSTArray<BSCreation> CreationArray;
    typedef std::_Func_base<void, BNetResult, uint64_t, const CreationArray&> ErasedCreationsHandler;

    extern const void* std_Func_impl_vftable_lambda_5168267b[];

    struct FeaturedCreationsCapture
    {
        FeaturedCreationsCapture(BNetResult& result, CreationArray& creationsOut)
            : result(result), creationsOut(creationsOut)
        {
        }

        BNetResult& result;
        CreationArray& creationsOut;
    };

    struct FeaturedCreationsHandler
    {
        explicit FeaturedCreationsHandler(FeaturedCreationsCapture captured)
            : vtable(std_Func_impl_vftable_lambda_5168267b), captured(captured)
        {
        }

        const void* vtable;
        FeaturedCreationsCapture captured;
        std::allocator<ErasedCreationsHandler> allocator;
    };

    typedef std::function<void(BNetResult, uint64_t, const CreationArray&)> CreationsCallback;

    class BSCreationClubManager
    {
    public:
        BNetResult GetFeaturedCreationsList(CreationArray& arCreationsOut);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;
    };
}

bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void*, bool);
uint64_t BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(void*, BSPlatform::CreationsCallback);
int BSPlatform_BSBethesdaPlatform_FlushRequest(void*, uint64_t);
void BSPlatform_BSCreation_dtor(void*);

namespace std
{
    template <>
    template <>
    inline void _Func_class<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::CreationArray&>::_Reset(
        BSPlatform::FeaturedCreationsCapture&& capture)
    {
        typedef BSPlatform::FeaturedCreationsHandler Handler;
        std::allocator<Handler> allocator;
        Handler* handler = allocator.allocate(1);
        allocator.construct(handler, std::move(capture));
        _Set(reinterpret_cast<BSPlatform::ErasedCreationsHandler*>(handler));
    }
}

BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetFeaturedCreationsList(CreationArray& arCreationsOut)
{
    static const size_t creationSize = 0x108;
    BNetResult eresult = RequestIncomplete;

    auto* creation = static_cast<unsigned char*>(arCreationsOut.data);
    if (creation)
    {
        const uint32_t size = arCreationsOut.size;
        if (size != 0)
        {
            size_t count = size;
            do
            {
                BSPlatform_BSCreation_dtor(creation);
                creation += creationSize;
            } while (--count != 0);
        }

        arCreationsOut.Deallocate();
        arCreationsOut.size = 0;
    }

    if (pParent && pParent->initialized && pAccountManager && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountManager, true))
    {
        const uint64_t request = BSPlatform_BSCreationClubManager_GetFeaturedCreationsListAsync(this, FeaturedCreationsCapture(eresult, arCreationsOut));
        if (request != uint64_t(-1))
        {
            BSPlatform_BSBethesdaPlatform_FlushRequest(pParent, request);
            return eresult;
        }
        return RequestRejected;
    }

    return LoginRequired;
}
