#include "f4_common.h"

#include "BSTArray.h"
#include <functional>
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"

extern char MemoryManager_Instance_cbuffer;           // src: PC_PDB_2019 cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;      // src: PC_PDB_2019 uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager&>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned); // src: PC_PDB_2019 0x141b0efd0

protected:
    static void UpdateInitState(char* buffer, unsigned* fence); // src: PC_PDB_2019 0x141b0f450
};

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

// src: RTTI

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item);
};

namespace BSPlatform
{
    // src: PC_PDB_2019
    class BSCreation;
    class BSSearchParams;

    // src: reasoned names for the synchronous request results
    enum BNetResult
    {
        RequestRejected = 2,
        RequestIncomplete = 4,
        LoginRequired = 7
    };

    // src: RTTI
    class BSBethesdaPlatform
    {
        virtual ~BSBethesdaPlatform();

        uint16_t platformFlags;
        bool initialized;

        friend class BSCreationClubManager;
        BNetResult FlushRequest(uint64_t request); // src: PC_PDB_2019 0x142577120
    };

    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool requireFullAccount) const; // src: PC_PDB_2019 0x1425b28d0
    };

    typedef BSTArray<BSCreation> CreationArray;
    typedef std::_Func_base<void, BNetResult, uint64_t, const CreationArray&> ErasedCreationsHandler;

    // src: RTTI for the purchased-creations completion handler
    extern const struct CreationsHandlerVtable std_Func_impl_vftable_lambda_72b2a867;

    struct PurchasedCreationsCapture
    {
        PurchasedCreationsCapture(BNetResult& result, CreationArray& creationsOut)
            : result(result), creationsOut(creationsOut)
        {
        }

        BNetResult& result;
        CreationArray& creationsOut;
    };

    // The heap-backed handler keeps the result and output alive by reference until the request is flushed.
    struct PurchasedCreationsHandler
    {
        explicit PurchasedCreationsHandler(PurchasedCreationsCapture captured)
            : vtable(&std_Func_impl_vftable_lambda_72b2a867), captured(captured)
        {
        }

        const CreationsHandlerVtable* vtable;
        PurchasedCreationsCapture captured;
        std::allocator<ErasedCreationsHandler> allocator;
    };

    typedef std::function<void(BNetResult, uint64_t, const CreationArray&)> CreationsCallback;

    // src: PC_PDB_2019
    class BSCreationClubManager
    {
    public:
        BNetResult GetPurchasedCreationsList(const BSSearchParams& arSearchParams, CreationArray& arCreationsOut);
        uint64_t GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, CreationsCallback callback);

    private:
        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;
    };
}

namespace std
{
    template <>
    template <>
    inline void _Func_class<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::CreationArray&>::_Reset(
        BSPlatform::PurchasedCreationsCapture&& capture)
    {
        typedef BSPlatform::PurchasedCreationsHandler Handler;
        std::allocator<Handler> allocator;
        Handler* handler = allocator.allocate(1);
        allocator.construct(handler, std::move(capture));
        _Set(reinterpret_cast<BSPlatform::ErasedCreationsHandler*>(handler));
    }
}

void BSPlatform_BSCreation_dtor(BSPlatform::BSCreation* creation);

// src: PC_PDB_2019 0x1425c54a0
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetPurchasedCreationsList(
    const BSSearchParams& arSearchParams, CreationArray& arCreationsOut)
{
    static const size_t creationSize = 0x108; // src: reasoned from the element stride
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
                BSPlatform_BSCreation_dtor(reinterpret_cast<BSCreation*>(creation));
                creation += creationSize;
            } while (--count != 0);
        }

        arCreationsOut.Deallocate();
        arCreationsOut.size = 0;
    }

    if (pParent && pParent->initialized && pAccountManager && pAccountManager->IsLoggedIn(true))
    {
        const uint64_t request = GetPurchasedCreationsListAsync(arSearchParams, PurchasedCreationsCapture(eresult, arCreationsOut));
        if (request != uint64_t(-1))
        {
            pParent->FlushRequest(request);
            return eresult;
        }
        return RequestRejected;
    }

    return LoginRequired;
}
