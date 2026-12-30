#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>

// src: PC_PDB_2019 0x1425b47a0 (BSPlatform/BSBNetAccountManager.cpp)

// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer;            // the singleton's storage
    static unsigned int MemoryManager_Instance_uiinitFence;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game's global operator new (src: PC_PDB_2019, MemoryManager.h)
inline void* operator new(size_t aSize)
{
    return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
}

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult, reduced)
    enum BNetResult
    {
        BNET_RESULT_PENDING = 4,
        BNET_RESULT_NOT_LOGGED_IN = 7
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    private:
        friend class BSBNetAccountManager;
        BNetResult FlushRequest(unsigned __int64 auiRequestID);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBNetAccountManager, reduced)
    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool abCheckServer) const;
        BNetResult UnlinkPS4(const char* apPassword);
        unsigned __int64 UnlinkPS4Async(const char* apPassword, std::function<void(BNetResult, unsigned __int64)> aCallback);

    private:
        // the unlink request's completion callback (stores the result)
        void UnlinkSyncCallback(BNetResult aeResult, unsigned __int64 auiRequestID, BNetResult* apResult);

        BSBethesdaPlatform* pParent;   // 00
    };
}

BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::UnlinkPS4(const char* apPassword)
{
    BNetResult eresult = BNET_RESULT_PENDING;
    if (IsLoggedIn(false))
    {
        unsigned __int64 uiRequestID = UnlinkPS4Async(apPassword,
            std::bind(&BSBNetAccountManager::UnlinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestID);
        return eresult;
    }
    return BNET_RESULT_NOT_LOGGED_IN;
}
