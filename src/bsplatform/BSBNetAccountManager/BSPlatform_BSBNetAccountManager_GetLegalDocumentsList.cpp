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

class BSLegalDocument {
public:
    uint8_t data[0x40];
    ~BSLegalDocument();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> LocalFn;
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
    void GetLegalDocumentsListSyncCallback(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized; }
public:
    BSBethesdaPlatform* pPlatform;

    uint64_t GetLegalDocumentsListAsync(bool abForce, Fn_t aCb);
    BNetResult GetLegalDocumentsList(bool abForce, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut);
};

// Dispatches GetLegalDocumentsList synchronously via GetLegalDocumentsListAsync and flushes the platform request.
// src: PC_PDB_2019 0x1425b5680
BNetResult BSBNetAccountManager::GetLegalDocumentsList(bool abDownloadContent, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arDocumentList) {
    BNetResult eresult = static_cast<BNetResult>(4);
    arDocumentList.Clear();
    if (IsReady()) {
        uint64_t reqId = GetLegalDocumentsListAsync(abDownloadContent, std::bind(&BSBNetAccountManager::GetLegalDocumentsListSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eresult, &arDocumentList));
        pPlatform->FlushRequest(reqId);
        return eresult;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
