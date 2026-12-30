#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>

extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, unsigned* initState);
void* MemoryManager_Allocate(void* pool, size_t size, unsigned int alignment, bool clear);

inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void operator delete(void* ptr)
{
    (void)ptr;
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_UNKNOWN_ERROR = 4,
    BNETRESULT_FAILURE = 7
};

class BSBethesdaPlatform
{
    friend class BSBNetAccountManager;
    BNetResult FlushRequest(uint64_t requestId);
};

class BSBNetAccountManager
{
public:
    BNetResult LinkXboxOne();
    bool IsLoggedIn(bool checkEntitlements) const;

private:
    void BSPlatform_BSBNetAccountManager_LinkSyncCallback(BNetResult result, uint64_t requestId, BNetResult* outResult);
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
};
}

typedef std::function<void(BSPlatform::BNetResult, uint64_t)> LinkCallback;

inline void UseCallback(LinkCallback callback)
{
    (void)callback;
}

// src: PC_PDB_2019 0x1425b4360
BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::LinkXboxOne()
{
    BNetResult eresult = BNET_UNKNOWN_ERROR;
    if (IsLoggedIn(false))
    {
        UseCallback(std::bind(&BSBNetAccountManager::BSPlatform_BSBNetAccountManager_LinkSyncCallback, this,
                              std::placeholders::_1, std::placeholders::_2, &eresult));

        pParent->FlushRequest(0xffffffffffffffffULL);
        return eresult;
    }
    return BNETRESULT_FAILURE;
}
