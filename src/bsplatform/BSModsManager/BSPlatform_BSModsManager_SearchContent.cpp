#include <cstdint>
#include <cstddef>
#include "shared/BSStorage.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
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



template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> LocalFn;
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
    void SearchContentSyncCallback(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSUserContent, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSUserContent, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t SearchContentAsync(const BSSearchParams& arParams, Fn_t aCb);
    BNetResult SearchContent(const BSSearchParams& arParams, BSTArray<BSUserContent, BSTArrayHeapAllocator>& arOut);
};

// Dispatches SearchContent synchronously via SearchContentAsync and flushes the platform request.
// src: PC_PDB_2019 0x142581970
BNetResult BSModsManager::SearchContent(const BSSearchParams& arSearchParams, BSTArray<BSUserContent, BSTArrayHeapAllocator>& arContentList) {
    BNetResult eresult = static_cast<BNetResult>(4);
    arContentList.Clear();
    if (IsReady()) {
        uint64_t reqId = SearchContentAsync(arSearchParams, std::bind(&BSModsManager::SearchContentSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eresult, &arContentList));
        pPlatform->FlushRequest(reqId);
        return eresult;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
