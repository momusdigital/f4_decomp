// src: PC_PDB_2019 0x1425b4dc0
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned* apInitFence);
};

inline void* operator new(size_t auiSize) {
    return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
}

namespace BSPlatform {

enum BNetResult {
    kBNetResult_Error = 4,
    kBNetResult_NotLoggedIn = 7
};

enum BNetPlatform {
    kBNetPlatform_None = 0
};

class BSBethesdaPlatform {
private:
    BNetResult FlushRequest(uint64_t auiRequestId);
    friend class BSBNetAccountManager;
};

class BSBNetAccountManager {
public:
    BSBethesdaPlatform* pParent;

    bool IsLoggedIn(bool abCheckSession) const;
    uint64_t VerifyLinkAsync(BNetPlatform aePlatform, std::function<void(BNetResult, uint64_t)> aCallback);
    void VerifyLinkSyncCallback(BNetResult aeResult, uint64_t auiRequestId, BNetResult* apeOutResult);

    BNetResult VerifyLink(BNetPlatform aePlatform);
};

BNetResult BSBNetAccountManager::VerifyLink(BNetPlatform aePlatform) {
    BNetResult eresult = kBNetResult_Error;
    if (IsLoggedIn(false)) {
        uint64_t uiRequestId = VerifyLinkAsync(
            aePlatform,
            std::bind(&BSBNetAccountManager::VerifyLinkSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pParent->FlushRequest(uiRequestId);
        return eresult;
    }
    return kBNetResult_NotLoggedIn;
}

}
