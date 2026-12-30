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
#include "BSTArray.h"

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        T* p = static_cast<T*>(data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i, ++p) {
                p->~T();
            }
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSLegalDocument {
public:
    uint8_t pad[0x40];
    ~BSLegalDocument();
};
class BSEntitlement {
public:
    uint8_t pad[0x30];
    ~BSEntitlement();
};
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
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
    void GetLegalDocumentsListSyncCallback(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arDocs, BNetResult* apOutRes, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>* apOut);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t aCb);
    BNetResult GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut);
};

// Dispatches GetUnacceptedLegalDocumentsList synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b5aa0
BNetResult BSBNetAccountManager::GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut) {
    BNetResult eRes = static_cast<BNetResult>(4);
    arOut.Clear();
    if (IsLoggedIn(false)) {
        uint64_t reqId = GetUnacceptedLegalDocumentsListAsync(std::bind(&BSBNetAccountManager::GetLegalDocumentsListSyncCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes, &arOut));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
