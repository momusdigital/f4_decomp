#include <cstdint>
#include <cstddef>
#include "shared/BSStorage.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "BSTArray_inst.h"
#define _VARIADIC_MAX 10

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern const char str_empty[];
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

#include <memory>
#include <functional>
#include "f4_common.h"
#include "BSTArray.h"




namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> LocalFn;
} // namespace BSPlatform

typedef BSPlatform::LocalFn Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void UploadBinaryDataSyncCallback(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t UploadBinaryDataAsync(const char* apId, std::unique_ptr<BSStorage> aStorage, Fn_t aCb);
    BNetResult UploadBinaryData(const char* apId, std::unique_ptr<BSStorage> aStorage);
};

// Dispatches UploadBinaryData synchronously via UploadBinaryDataAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257e5b0
BNetResult BSModsManager::UploadBinaryData(const char* apContentId, std::unique_ptr<BSStorage> aupSource) {
    BNetResult eresult = static_cast<BNetResult>(4);
    if (IsReady()) {
        uint64_t reqId = UploadBinaryDataAsync(apContentId, std::move(aupSource), std::bind(&BSModsManager::UploadBinaryDataSyncCallback, this, std::placeholders::_1, std::placeholders::_2, &eresult));
        pPlatform->FlushRequest(reqId);
    } else {
        eresult = static_cast<BNetResult>(7);
    }
    return eresult;
}

} // namespace BSPlatform
