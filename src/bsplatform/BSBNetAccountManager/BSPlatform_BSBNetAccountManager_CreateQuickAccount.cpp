#include <cstdint>
#include <cstddef>
#define _VARIADIC_MAX 10

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();

#include <functional>
#include "f4_common.h"

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> LocalFn;
} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void CreateQuickAccountSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arInfo, Fn_t aCb);
    BNetResult CreateQuickAccount(const BSBNetAccountInfo& arInfo);
};

// Dispatches CreateQuickAccount synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3660
BNetResult BSBNetAccountManager::CreateQuickAccount(const BSBNetAccountInfo& arAccountInfo) {
    BNetResult eresult = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = CreateQuickAccountAsync(arAccountInfo, std::bind(&BSBNetAccountManager::CreateQuickAccountSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pPlatform->FlushRequest(reqId);
        return eresult;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
