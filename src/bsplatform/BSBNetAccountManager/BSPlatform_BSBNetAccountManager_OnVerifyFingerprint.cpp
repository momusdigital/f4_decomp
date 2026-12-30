#include "f4_common.h"
#include <atomic>

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call(void);
}

extern unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern unsigned char BSPlatform_BSAsyncRequest[];

enum BNetError : __int64  // src: PDB 1.10.155
{
    BNET_ERROR_CLIENT = 0,
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(__int64, BNetError, const void*);
void* BSPlatform_BSBethesdaPlatform_GetRequest(void*, __int64);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(void*, __int64);
int BSPlatform_GetBNetResult(BNetError);
void* RTDynamicCast(void*, int, const void*, const void*, int);

// A callable whose target is dispatched through the third vftable slot.  src: PDB 1.10.155
struct VerifyFunction
{
    void* impl;

    operator bool() const { return impl != nullptr; }

    void operator()(int* result, __int64* ids) const
    {
        if (impl == nullptr)
            std::_Xbad_function_call();
        void** vtable = *(void***)impl;
        ((void(__fastcall*)(void*, int*, __int64*))vtable[2])(impl, result, ids);
    }
};

// src: PDB 1.10.155
struct VerifyRequest
{
    char pad[0x58];
    VerifyFunction callback;
};

// BSPlatform::BSBNetAccountManager  // src: PDB 1.10.155
struct BSBNetAccountManager
{
    void* pParent;

    // BSPlatform::BSBNetAccountManager::OnVerifyFingerprint  // src: PDB 1.10.155
    void BSPlatform_BSBNetAccountManager_OnVerifyFingerprint(unsigned __int64 operationId, bool result, BNetError errorCode, const void* httpResponse);
};

void BSBNetAccountManager::BSPlatform_BSBNetAccountManager_OnVerifyFingerprint(unsigned __int64 aOperationId, bool abResult, BNetError aeErrorCode, const void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);

    void* request = BSPlatform_BSBethesdaPlatform_GetRequest(this->pParent, aOperationId);
    if (request != nullptr)
    {
        int bnetResult = 0;  // BNET_SUCCESS
        VerifyRequest* verifyRequest = (VerifyRequest*)RTDynamicCast(request, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor, BSPlatform_BSAsyncRequest, bnetResult);
        if (verifyRequest != nullptr)
        {
            if (!abResult || aeErrorCode != 0)
                bnetResult = BSPlatform_GetBNetResult(aeErrorCode);

            if (verifyRequest->callback)
            {
                __int64 ids[1];
                std::atomic_signal_fence(std::memory_order_seq_cst);
                __int64 t2 = aOperationId;
                ids[0] = t2;
                int resultSlot = bnetResult;
                verifyRequest->callback(&resultSlot, ids);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(this->pParent, aOperationId);
    }
}
