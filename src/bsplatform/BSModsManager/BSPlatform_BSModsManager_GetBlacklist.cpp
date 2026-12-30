#include <cstdint>
#include <cstddef>
#include "shared/DynamicMemoryManagementPol.h"
#define _VARIADIC_MAX 10

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}
extern void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);
extern void* MemoryManager_Allocate(char* mgr, size_t sz, unsigned int align, bool aligned);
extern void MemoryManager_Deallocate(char* mgr, void* ptr, bool aligned);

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
    T* pData;
    uint16_t usLen;
    uint16_t usMaxLen;
    uint32_t pad0c;
    __forceinline ~BSStringT() {
        T* s = pData;
        if (s) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, s, false);
            pData = nullptr;
        }
    }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    __forceinline void Clear() {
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> LocalFn;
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

class BSModsManager {
    void GetBlacklistSyncCallback(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized; }
public:
    BSBethesdaPlatform* pPlatform;

    uint64_t GetBlacklistAsync(Fn_t aCb);
    BNetResult GetBlacklist(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arOut);
};

// Dispatches GetBlacklist synchronously via GetBlacklistAsync and flushes the platform request.
// src: PC_PDB_2019 0x142582560
BNetResult BSModsManager::GetBlacklist(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arBlacklist) {
    BNetResult eresult = static_cast<BNetResult>(4);
    arBlacklist.Clear();
    if (IsReady()) {
        uint64_t reqId = GetBlacklistAsync(std::bind(&BSModsManager::GetBlacklistSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eresult, &arBlacklist));
        pPlatform->FlushRequest(reqId);
        return eresult;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
