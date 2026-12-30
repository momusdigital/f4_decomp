#include <cstdint>
#include <cstddef>
#include "shared/BSStorage.h"
#include "shared/DynamicMemoryManagementPol.h"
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

#include <functional>
#include "f4_common.h"
#include "BSTArray.h"


template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(str_empty, 0); }
};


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

typedef std::function<void(BNetResult, uint64_t, const char*)> LocalFn;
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
    void CreateUGCSyncCallback(BNetResult aeRes, uint64_t auiReqId, const char* apStr, BNetResult* apOutRes, BSStringT<char, -1, DynamicMemoryManagementPol>* apOutId);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t CreateUGCAsync(const BSUserContent& arContent, Fn_t aCb);
    BNetResult CreateUGC(const BSUserContent& arContent, BSStringT<char, -1, DynamicMemoryManagementPol>& arOutId);
};

// Dispatches CreateUGC synchronously via CreateUGCAsync and flushes the platform request.
// src: PC_PDB_2019 0x14257cce0
BNetResult BSModsManager::CreateUGC(const BSUserContent& arContent, BSStringT<char, -1, DynamicMemoryManagementPol>& arContentId) {
    BNetResult eresult = static_cast<BNetResult>(4);
    arContentId.Clear();
    if (IsReady()) {
        uint64_t reqId = CreateUGCAsync(arContent, std::bind(&BSModsManager::CreateUGCSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eresult, &arContentId));
        pPlatform->FlushRequest(reqId);
        return eresult;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
