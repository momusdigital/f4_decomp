// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSFixedString.h"
#include <new>
#include <type_traits>
#include <xutility>
#include "shared/CallbackBase.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSStorage.h"

// @f4 0x14257e010  bsplatform/BSModsManager.cpp:430
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetUGCAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSUserContent[];
extern const char str_bnet_Ugc_GetDetailedContent[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnGetUGC();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSUserContent&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSUserContent; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_GetDetailedContent(void* sess, const char* apId, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetUGCAsync(const char* apId, Fn_t aCallback);
};

// Submits GetUGCAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257e010
uint64_t BSModsManager::GetUGCAsync(const char* apContentId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_GetDetailedContent(pAccountMgr->GetSession(), apContentId, CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetUGC));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_GetDetailedContent);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257e380  bsplatform/BSModsManager.cpp:547
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_DeleteUGCAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Delete[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnDeleteUGC();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Delete(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257e380
uint64_t Manager::SubmitAsync(const char* apContentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Delete(pAccountMgr->GetSession(), apContentId, CallbackBind(this, BSPlatform_BSModsManager_OnDeleteUGC));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Delete);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_DeleteUGCAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257efb0  bsplatform/BSModsManager.cpp:986
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_DownloadImageAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_DownloadPreview[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnDownloadImage();
extern void* operator_new(size_t size);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) { return operator_new(sz); }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_DownloadPreview(void* sess, const char* url, size_t sz1, uint8_t* buf, size_t sz2, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCallback);
};

// Submits DownloadImageAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257efb0
uint64_t BSModsManager::DownloadImageAsync(const char* apImageURL, uint8_t* apImageBuffer, size_t auiBufferSize, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apImageURL && *apImageURL && apImageBuffer && auiBufferSize) {
        AsyncOp asyncProxy = bnet_Ugc_DownloadPreview(pAccountMgr->GetSession(), apImageURL, auiBufferSize, apImageBuffer, auiBufferSize, CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnDownloadImage));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_DownloadPreview);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_DownloadImageAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f320  bsplatform/BSModsManager.cpp:1111
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_SubscribeAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Subscribe[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnSubscribe();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Subscribe(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f320
uint64_t Manager::SubmitAsync(const char* apContentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Subscribe(pAccountMgr->GetSession(), apContentId, CallbackBind(this, BSPlatform_BSModsManager_OnSubscribe));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Subscribe);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_SubscribeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f650  bsplatform/BSModsManager.cpp:1219
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_UnsubscribeAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Unsubscribe[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Unsubscribe(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f650
uint64_t Manager::SubmitAsync(const char* apContentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Unsubscribe(pAccountMgr->GetSession(), apContentId, CallbackBind(this, BSPlatform_BSModsManager_OnUnsubscribe));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Unsubscribe);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_UnsubscribeAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f980  bsplatform/BSModsManager.cpp:1327
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_FollowAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Follow[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnFollow();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Follow(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f980
uint64_t Manager::SubmitAsync(const char* apContentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Follow(pAccountMgr->GetSession(), apContentId, CallbackBind(this, BSPlatform_BSModsManager_OnFollow));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Follow);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_FollowAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257fcb0  bsplatform/BSModsManager.cpp:1435
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_UnfollowAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Unfollow[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnfollow();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Unfollow(void* session, const char* apStr, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fcb0
uint64_t Manager::SubmitAsync(const char* apContentId, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Unfollow(pAccountMgr->GetSession(), apContentId, CallbackBind(this, BSPlatform_BSModsManager_OnUnfollow));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Unfollow);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_UnfollowAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257fff0  bsplatform/BSModsManager.cpp:1545
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_RateContentAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Rate[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnRateContent();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    Func kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    Func&& SetVtbl(Func&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, Func&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, int32_t aiVal, Func aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp bnet_Ugc_Rate(void* session, const char* apStr, int32_t aiVal, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fff0
uint64_t Manager::SubmitAsync(const char* apContentId, int32_t aiRating, Func aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Rate(pAccountMgr->GetSession(), apContentId, aiRating, CallbackBind(this, BSPlatform_BSModsManager_OnRateContent));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Rate);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_RateContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142580360  bsplatform/BSModsManager.cpp:1650
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_FlagContentAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* bnet_BaseCallback_vftable[];
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* bnet_CallbackBind_vftable_bnet_std_BSModsManager[];
extern void* BSPlatform_BSAsyncRequest_vftable[];
extern const char str_bnet_Ugc_Flag[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnFlagContent();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);
extern int32_t BSPlatform_GetBDKAbuseType(int32_t eType);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub s1;
    uint8_t pad40[0x200];
    CallbackSub s2;
    uint8_t pad250[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback() { vtbl = bnet_BaseCallback_vftable; }
};

struct CallbackBind : public BaseCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : BaseCallback() {
        vtbl = bnet_CallbackBind_vftable_bnet_std_BSModsManager;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_Flag(void* sess, const char* apId, const char* apReason, int32_t eFlag, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t FlagContentAsync(const char* apId, int32_t eType, const char* apReason, Fn_t aCallback);
};

// Submits FlagContentAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580360
uint64_t BSModsManager::FlagContentAsync(const char* apContentId, int32_t aeAbuseType, const char* apMessage, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp asyncProxy = bnet_Ugc_Flag(pAccountMgr->GetSession(), apContentId, apMessage, BSPlatform_GetBDKAbuseType(aeAbuseType), CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnFlagContent));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_Flag);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_FlagContentAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142581720  bsplatform/BSModsManager.cpp:2152
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetFeaturedContentListAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent[];
extern const char str_bnet_Ugc_ListFeatured[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnGetFeaturedContentList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    BSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSTArray_BSUserContent; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_ListFeatured(const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetFeaturedContentListAsync(Fn_t aCallback);
};

// Submits GetFeaturedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142581720
uint64_t BSModsManager::GetFeaturedContentListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        AsyncOp asyncProxy = bnet_Ugc_ListFeatured(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetFeaturedContentList));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListFeatured);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetFeaturedContentListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582250  bsplatform/BSModsManager.cpp:2435
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetCategoriesListAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSStringT[];
extern const char str_bnet_Ugc_ListCategories[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnGetCategories();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct LocalBSFixedString {
    const char* pData;
    LocalBSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    LocalBSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSStringT; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_ListCategories(const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetCategoriesListAsync(Fn_t aCallback);
};

// Submits GetCategoriesListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142582250
uint64_t BSModsManager::GetCategoriesListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp asyncProxy = bnet_Ugc_ListCategories(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetCategories));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListCategories);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetCategoriesListAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582490  bsplatform/BSModsManager.cpp:2545
namespace ns_BSPlatform_BSModsManager_GetCategoriesListCached {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct CreationString
{
    char* data;
    uint16_t length, capacity;

    ~CreationString() throw()
    {
        char* p = data;
        if (p)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
            data = 0;
        }
    }
};

struct StringList : public BSTArrayHeapAllocator
{
    BSTArrayBase elements;
};

struct BSModsManager
{
    uint8_t* info;                  // 0x00
    char pad[0x18];
    StringList strings;   // 0x20
    int GetCategoriesListCached(StringList* list);
};

void BSTArray_CopyTo_BSStringT(const StringList* source, StringList* destination);

int BSModsManager::GetCategoriesListCached(StringList* arCategories)
{
    int result = 0;
    CreationString* items = (CreationString*)arCategories->data;
    if (items)
    {
        uint32_t count = arCategories->elements.size;
        if (count)
        {
            uint64_t n = count;
            CreationString* e = items;
            do {
                e->~CreationString();
                ++e;
            } while (--n != 0);
        }
        arCategories->Deallocate();
        arCategories->elements.size = 0;
    }
    if (info && info[0xa])
        BSTArray_CopyTo_BSStringT(&strings, arCategories);
    else
        result = 6;
    return result;
}
}   // namespace ns_BSPlatform_BSModsManager_GetCategoriesListCached

// @f4 0x1425826c0  bsplatform/BSModsManager.cpp:2591
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_GetBlacklistAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSStringT[];
extern const char str_bnet_Ugc_ListBlacklistedContent[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnGetBlacklist();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void bnet_impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> LocalFn;

struct AsyncOp {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp() {}
    AsyncOp(const AsyncOp& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp() { bnet_impl_Observer_Release(this); }
};

struct CallbackSub {
    uint64_t m00;
    uint8_t m08;
    CallbackSub() : m00(0), m08(0) {}
};

struct BaseCallback {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub s1;
    uint8_t pad48[0x200];
    CallbackSub s2;
    uint8_t pad258[0x1f8];

    BaseCallback()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback() { }
};

struct MidCallback : public BaseCallback {
    virtual ~MidCallback() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind : public MidCallback {
    void* pObj;
    void (*pHandler)();
    CallbackBind(void* obj, void (*handler)()) : MidCallback() {
        pObj = obj;
        pHandler = handler;
    }
};

struct LocalBSFixedString {
    const char* pData;
    LocalBSFixedString() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase {
    void* vtbl;
    AsyncOp kOp;
    int64_t iTimestamp;
    LocalBSFixedString kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase(const AsyncOp& arOp)
        : vtbl(BSPlatform_BSAsyncRequestBase_vftable), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct BSAsyncRequest : public BSAsyncRequestBase {
    LocalFn kCallback;
    __forceinline void* operator new(size_t sz) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
    void operator delete(void* p);
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSStringT; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Ugc_ListBlacklistedContent(const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct AccountMgr { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform* pPlatform;
    AccountMgr* pAccountMgr;
    uint64_t GetBlacklistAsync(Fn_t aCallback);
};

// Submits GetBlacklistAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425826c0
uint64_t BSModsManager::GetBlacklistAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp asyncProxy = bnet_Ugc_ListBlacklistedContent(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetBlacklist));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Ugc_ListBlacklistedContent);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_GetBlacklistAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425828f0  bsplatform/BSModsManager.cpp:2681
namespace ns_BSPlatform_BSModsManager_IsValidForCurrentPlatform {
namespace bnet
{
    enum Platform
    {
        Platform_Unknown = 0
    };

    // A small array with inline storage: the heap block is in use when its two pointers differ.
    struct PlatformArray
    {
        Platform* pHeapBegin;        // 0x00
        Platform* pHeapEnd;          // 0x08
        unsigned long long uiUnk10;  // 0x10
        unsigned long long uiSize;   // 0x18
        Platform kInline[1];         // 0x20

        const Platform* data() const { return pHeapBegin != pHeapEnd ? pHeapBegin : kInline; }
        const Platform* begin() const { return data(); }
        const Platform* end() const { return pHeapBegin != pHeapEnd ? pHeapBegin + uiSize : kInline + uiSize; }
    };

    struct UgcContent
    {
        char cUnk0000[0x20d8];
        PlatformArray kPlatforms;  // 0x20D8
    };
}

namespace BSPlatform
{
    class BSModsManager
    {
    public:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
    };
}

unsigned int bnet_GetCurrentPlatform();

// src: PC_PDB_2019 0x1425828f0
bool BSPlatform::BSModsManager::IsValidForCurrentPlatform(const bnet::UgcContent& arContent)
{
    bool bValid = false;
    for (const bnet::Platform* it = arContent.kPlatforms.begin(), *itEnd = arContent.kPlatforms.end(); it != itEnd; ++it)
    {
        const unsigned int uiPlatform = *it;
        if (uiPlatform == bnet_GetCurrentPlatform())
        {
            bValid = true;
            break;
        }
    }
    return bValid;
}
}   // namespace ns_BSPlatform_BSModsManager_IsValidForCurrentPlatform

// @f4 0x142582990  bsplatform/BSModsManager.cpp:194
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_OnCreateUGC {
// src: PC_PDB_2019 0x142582990
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int m_status;
  int m_code;
};

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};

class CreationId {
public:
  const char* c_str() const { return m_alt != m_data ? m_data : m_buffer; }

  const char* m_data;
  uint64_t unk08;
  const char* m_alt;
  uint64_t unk18;
  char m_buffer[0x40];
};

class UgcCreationResult {
public:
  uint64_t unk00;
  CreationId id;
};
}

extern const char str_empty[];

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSModsManager::OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const char*)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result;
      if (arHttpResponseInfo.m_status == 409 && arHttpResponseInfo.m_code == 13002)
        result = static_cast<BNetResult>(0x111);
      else if (arHttpResponseInfo.m_status == 400 && arHttpResponseInfo.m_code == 5001)
        result = static_cast<BNetResult>(0x112);
      else
        result = GetBNetResult(aeErrorCode);
      if (pTypedRequest->callback) {
        if (aspResult.get() && result == BNETRESULT_OK) {
          pTypedRequest->callback(result, aOperationId, aspResult.get()->id.c_str());
        } else {
          pTypedRequest->callback(result, aOperationId, str_empty);
        }
      }
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnCreateUGC
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582ae0  bsplatform/BSModsManager.cpp:340
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_OnUpdateUGC {
// src: PC_PDB_2019 0x142582ae0
#define _VARIADIC_MAX 10

namespace bnet_std {
struct void_t {};
}

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int iStatus;  // 0x00
  int iCode;    // 0x04
};
}

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0, BNETRESULT_UGC_111 = 0x111, BNETRESULT_UGC_112 = 0x112 };

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();

  uint64_t unk08[7];  // 0x08
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;  // 0x40
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                   const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

inline BNetResult GetUGCResult(bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo) {
  if (!aeError)
    return BNETRESULT_OK;
  if (arInfo.iStatus == 409 && arInfo.iCode == 9000)
    return BNETRESULT_UGC_111;
  if (arInfo.iStatus == 400 && arInfo.iCode == 5001)
    return BNETRESULT_UGC_112;
  return GetBNetResult(aeError);
}

void BSModsManager::OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                                const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult eResult = GetUGCResult(aeErrorCode, arHttpResponseInfo);
      if (pTypedRequest->callback)
        pTypedRequest->callback(eResult, aOperationId);
    }
    pParent->DeleteRequest(aOperationId);
  }
}

}
}   // namespace ns_BSPlatform_BSModsManager_OnUpdateUGC
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582bf0  bsplatform/BSModsManager.cpp:459
namespace ns_BSPlatform_BSModsManager_OnGetUGC {

template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// Layout only (the BSUserContent constructor and destructor are out of line).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    // Only the leading members up to the one this function reads (layout from BSUserContent::SetContent).
    // Field names and the bool template arguments are guesses; the capacities follow from the offsets.
    class UgcContent
    {
    public:
        _impl::FixedString<16, false, false, _impl::StdAllocator<char> > m_contentId;     // guessed name
        _impl::FixedString<128, false, false, _impl::StdAllocator<char> > m_title;        // guessed name
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_description;  // guessed name
        _impl::FixedString<64, false, false, _impl::StdAllocator<char> > m_currencyId;    // guessed name and capacity
    };

    template <class T>
    class UniquePtr
    {
    public:
        T* operator->() const { return m_ptr; }
        T& operator*() const { return *m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class HttpResponseInfo
    {
    public:
        int m_status;
        int m_code;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_serverMessage;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_additionalInformation;
    };
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0,
        BNET_RESULT_WRONG_CURRENCY = 0x10d   // guessed name
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSUserContent
    {
    public:
        BSUserContent();
        ~BSUserContent();
        void SetContent(const bnet::UgcContent& arContent);

        // Layout from the constructor (0x14256cda0) and SetContent; names unknown.
        bool bUnknown00;            // meaning unknown
        BSString sUnknown08;        // meaning unknown
        BSString sUnknown18;        // meaning unknown
        BSString sUnknown28;        // meaning unknown
        BSString sUnknown38;        // meaning unknown
        BSString sUnknown48;        // meaning unknown
        unsigned int uiUnknown58;   // meaning unknown
        unsigned int uiUnknown5C;   // meaning unknown
        bool bUnknown60;            // meaning unknown
        bool bUnknown61;            // meaning unknown
        bool bUnknown62;            // meaning unknown
        BSString sUnknown68;        // meaning unknown
        unsigned __int64 uiUnknown78;   // meaning unknown
        unsigned int uiUnknown80;   // meaning unknown
        unsigned __int64 uiUnknown88;   // meaning unknown
        unsigned __int64 uiUnknown90;   // meaning unknown
        unsigned __int64 uiUnknown98;   // meaning unknown
        unsigned __int64 uiUnknownA0;   // meaning unknown
        unsigned int uiUnknownA8;   // meaning unknown
        BSString sUnknownB0;        // meaning unknown
        unsigned __int64 uiUnknownC0;   // meaning unknown
        BSTArray<void*> kUnknownC8;     // meaning and element type unknown
        BSTArray<void*> kUnknownE0;     // meaning and element type unknown
        BSTArray<void*> kUnknownF8;     // meaning and element type unknown
        BSTArray<void*> kUnknown110;    // meaning and element type unknown
        BSTArray<void*> kUnknown128;    // meaning and element type unknown
        BSTArray<void*> kUnknown140;    // meaning and element type unknown
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSModsManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager;

    class BSModsManager
    {
    private:
        void OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                      bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };
}

const char* BSPlatform_GetProductName();   // BSPlatform::GetVirtualCurrencyId (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const BSUserContent&)> UGCCallback;

    // src: PC_PDB_2019 0x142582bf0
    void BSModsManager::OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                                 bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<UGCCallback>* pRequest = dynamic_cast<BSAsyncRequest<UGCCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                BSUserContent userContent;
                if (aspResult && eResult == BNET_RESULT_OK) {
                    if (_stricmp(aspResult->m_currencyId.c_str(), BSPlatform_GetProductName()) == 0)
                        userContent.SetContent(*aspResult);
                    else
                        eResult = BNET_RESULT_WRONG_CURRENCY;
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, userContent);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnGetUGC

// @f4 0x142582d50  bsplatform/BSModsManager.cpp:576
namespace ns_BSPlatform_BSModsManager_OnDeleteUGC {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

struct BSAsyncRequestBase
{
    virtual ~BSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest : BSAsyncRequestBase
{
    virtual ~BSAsyncRequest();
    Callback callback;
};

typedef BSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];   // source type descriptor
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];   // target type descriptor
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* pParent;
    void OnDeleteUGC(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

void BSModsManager::OnDeleteUGC(unsigned long long aOperationId, void* aVoid,
                   void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnDeleteUGC

// @f4 0x142582e20  bsplatform/BSModsManager.cpp:692
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_OnUploadBinaryData {
#define _VARIADIC_MAX 10

namespace bnet
{
enum BNetError : unsigned __int64
{
    Success = 0
};

class HttpResponseInfo;
class IUgcUploader;

class UgcChunkUploadResult
{
public:
    enum Status
    {
        Completed = 0,
        WaitingForNextChunk = 1,
        Cancelled = 2
    };

    Status GetStatus() const { return m_status; }

    BNetError UploadNextChunk(const unsigned char* apChunk, unsigned __int64 auiChunkSize);

    IUgcUploader* m_uploader;
    Status m_status;
    unsigned __int64 m_lastChunkId;
    unsigned __int64 m_uploadId;
    void* m_uploaderMutex;
};

template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }

    T* m_ptr;
    void (*m_deleter)(T*);
};
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_SUCCESS = 0,
    BNET_UNKNOWN_ERROR = 4,
    BNET_CANCELLED = 15,
    BNET_CONTENT_BUFFER_ERROR = 0x119
};

class BSBNetAccountManager;
class BSModsManager;
class BSStorage;

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

template <class TFunc>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    TFunc callback;
};

class BSUploadRequest : public BSAsyncRequest<std::function<void __cdecl(BNetResult, unsigned __int64)> >
{
public:
    bool PrepareNextChunk();

    std::unique_ptr<BSStorage, std::default_delete<BSStorage> > upSource;
    unsigned __int64 uiUploadDataSize;
    std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]> > upChunkBuffer;
    unsigned __int64 uiCurrentChunkSize;
    unsigned __int64 uiTotalChunks;
    unsigned __int64 uiTotalBytesUploaded;
    unsigned __int64 uiTotalChunksUploaded;
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;

    friend class BSModsManager;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

template <class TChar, int IMaxLen, template <class, class> class TMgmt>
class BSStringT;

template <class TChar, class TMaxLen>
class DynamicMemoryManagementPol;

class BSModsManager
{
public:
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);
    ~BSModsManager();

private:
    void OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};
}

// src: PC_PDB_2019 0x142582e20
void BSPlatform::BSModsManager::OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    if (BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId))
    {
        BSUploadRequest* pRequest = dynamic_cast<BSUploadRequest*>(pRequestBase);
        if (aspResult.get() && pRequest)
        {
            if (aeErrorCode == bnet::Success)
            {
                bnet::UgcChunkUploadResult::Status status = aspResult->GetStatus();
                if (status == bnet::UgcChunkUploadResult::WaitingForNextChunk)
                {
                    if (pRequest->PrepareNextChunk())
                    {
                        aspResult->UploadNextChunk(pRequest->upChunkBuffer.get(), pRequest->uiCurrentChunkSize);
                        return;
                    }
                    if (pRequest->callback)
                        pRequest->callback(BNET_CONTENT_BUFFER_ERROR, aOperationId);
                }
                else
                {
                    BNetResult result = BNET_SUCCESS;
                    if (status != bnet::UgcChunkUploadResult::Completed)
                    {
                        // Q14: test != Cancelled so the cmovne loads BNET_CANCELLED then BNET_UNKNOWN_ERROR
                        result = (status != bnet::UgcChunkUploadResult::Cancelled) ? BNET_UNKNOWN_ERROR : BNET_CANCELLED;
                    }
                    if (pRequest->callback)
                        pRequest->callback(result, aOperationId);
                }
                // Q14: delete in each finishing branch so this stays in r14 and the status callback keeps r8-before-edx order
                pParent->DeleteRequest(aOperationId);
            }
            else
            {
                if (pRequest->callback)
                    pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
                pParent->DeleteRequest(aOperationId);
            }
        }
        else if (pRequest)
        {
            if (pRequest->callback)
                pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnUploadBinaryData
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582fb0  bsplatform/BSModsManager.cpp:879
namespace ns_BSPlatform_BSModsManager_OnDownloadBinaryData {
extern const char str_empty[];
extern const uint64_t bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
  T *m_ptr;
  void (*m_deleter)(T *);
  T *operator->() const { return m_ptr; }
};
class IDownloader;
namespace _impl {
class SharedMutex;
}
class FileChunk {
public:
  IDownloader *m_fileDownloader;
  _impl::SharedMutex *m_fileDownloaderMutex;
  unsigned char *m_buffer;
  uint64_t m_bytesRead;
  uint64_t m_bytesToRead;
  bool m_chunkRequested;
  bool IsLast() const {
    if (m_bytesToRead == bnet_FileChunk_UNKNOWN_SIZE)
      return m_bytesRead == 0;
    return m_bytesToRead == 0;
  }
};
} // namespace bnet

extern uint64_t bnet_FileChunk_GetNextChunk(bnet::FileChunk *, unsigned char *, uint64_t);

namespace BSStorageDefs {
enum ErrorCode {};
enum SeekMode {};
} // namespace BSStorageDefs

namespace BSPlatform {
enum BNetResult { kSuccess = 0, kWriteFailed = 276 };
BNetResult GetBNetResult(bnet::BNetError);
class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t, bnet::BNetError,
                                       const bnet::HttpResponseInfo &);
};
class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  unsigned char asyncProxy[32];
  int64_t iCreateTime;
  BSFixedString sName;
  unsigned uNameCrc32;
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
};
class BSDownloadRequest
    : public BSAsyncRequest<
          std::function<void(BNetResult, uint64_t, const char *)>> {
public:
  std::unique_ptr<unsigned char[]> upBuffer;
  uint64_t uiBufferSize;
  uint64_t uiDownloadSize;
  std::unique_ptr<BSStorage> upStorageOut;
  struct {
    char *pString;
    unsigned short sLen, sMaxLen;
  } sFileName;
  const char *GetFileName() const {
    return sFileName.pString ? sFileName.pString : str_empty;
  }
};
class BSBethesdaPlatform {
  friend class BSModsManager;
  BSAsyncRequestBase *GetRequest(uint64_t) const;

public:
  bool DeleteRequest(uint64_t);
};
class BSModsManager {
  BSBethesdaPlatform *pParent;
  void OnDownloadBinaryData(uint64_t, bnet::UniquePtr<bnet::FileChunk> &&,
                            bnet::BNetError, const bnet::HttpResponseInfo &);
};

// src: PC_PDB_2019 0x142582fb0
void BSModsManager::OnDownloadBinaryData(
    uint64_t aOperationId, bnet::UniquePtr<bnet::FileChunk> &&aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::HttpResponseInfo &arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode,
                                         arHttpResponseInfo);
  BSAsyncRequestBase *base = pParent->GetRequest(aOperationId);
  if (!base)
    return;
  BSDownloadRequest *request = dynamic_cast<BSDownloadRequest *>(base);
  if (!request)
    return;
  if (aeErrorCode == bnet::kSuccess && aspResult.m_ptr &&
      request->upStorageOut) {
    if (request->upStorageOut->Write(aspResult->m_bytesRead,
                                     aspResult->m_buffer) == 0) {
      if (aspResult->IsLast()) {
        request->upStorageOut.reset();
        if (request->callback)
          request->callback(kSuccess, aOperationId, request->GetFileName());
        pParent->DeleteRequest(aOperationId);
      } else {
        bnet_FileChunk_GetNextChunk(aspResult.m_ptr, request->upBuffer.get(),
                      request->uiBufferSize);
      }
    } else {
      request->upStorageOut.reset();
      if (request->callback)
        request->callback(kWriteFailed, aOperationId, request->GetFileName());
      pParent->DeleteRequest(aOperationId);
    }
  } else {
    if (request->callback)
      request->callback(GetBNetResult(aeErrorCode), aOperationId,
                        request->GetFileName());
    pParent->DeleteRequest(aOperationId);
  }
}
} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_OnDownloadBinaryData

// @f4 0x1425831d0  bsplatform/BSModsManager.cpp:1015
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_OnDownloadImage {
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : __int64 { BNET_OK };
class HttpResponseInfo;

template <class T> class UniquePtr {
public:
    T* get() const { return pObject; }
    T* pObject;
};
}

extern void* bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet {
class FileChunk {
public:
    bool IsEmpty() const
    {
        if (pData == bnet_FileChunk_UNKNOWN_SIZE)
            return uiSize == 0;
        return pData == 0;
    }
    unsigned __int64 uiPad[3];
    unsigned __int64 uiSize;
    void* pData;
};
}

namespace BSPlatform {
enum BNetResult { BNET_RESULT_OK = 0, BNET_RESULT_NOT_FOUND = 4 };
BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    unsigned __int64 uiPad[7];
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Callback Callback;
};

typedef std::function<void(BNetResult, unsigned __int64)> DownloadCallback;

class BSBNetAccountManager;
class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);
};

class BSModsManager {
private:
    void OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
};

// src: PC_PDB_2019 0x1425831d0
void BSModsManager::OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase) {
        BSAsyncRequest<DownloadCallback>* pRequest = dynamic_cast<BSAsyncRequest<DownloadCallback>*>(pBase);
        if (pRequest) {
            bnet::FileChunk* pChunk = aspResult.get();
            if (pChunk) {
                if (aeErrorCode == bnet::BNET_OK) {
                    if (pChunk->IsEmpty()) {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_OK, aOperationId);
                    } else {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_NOT_FOUND, aOperationId);
                    }
                } else {
                    if (pRequest->Callback)
                        pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
                }
            } else {
                if (pRequest->Callback)
                    pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSModsManager_OnDownloadImage
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142583310  bsplatform/BSModsManager.cpp:1140
namespace ns_BSPlatform_BSModsManager_OnSubscribe {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* message);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* pParent;
};

// The two integers the response message carries.
struct HttpResponseInfo
{
    int m_status;
    int m_code;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnSubscribe(BSModsManager* a_self, unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, HttpResponseInfo* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->pParent, aOperationId);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (arHttpResponseInfo->m_status != 0x199 || arHttpResponseInfo->m_code != 0x32d7) {
                result = BSPlatform_GetBNetResult(aeErrorCode);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnSubscribe

// @f4 0x142583400  bsplatform/BSModsManager.cpp:1248
namespace ns_BSPlatform_BSModsManager_OnUnsubscribe {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* message);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* pParent;
};

// The two integers the response message carries.
struct HttpResponseInfo
{
    int m_status;
    int m_code;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnUnsubscribe(BSModsManager* a_self, unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, HttpResponseInfo* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->pParent, aOperationId);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (arHttpResponseInfo->m_status != 0x190 || arHttpResponseInfo->m_code != 0x32d8) {
                result = BSPlatform_GetBNetResult(aeErrorCode);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnUnsubscribe

// @f4 0x1425834f0  bsplatform/BSModsManager.cpp:1356
namespace ns_BSPlatform_BSModsManager_OnFollow {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* message);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" int BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* pParent;
};

// The two integers the response message carries.
struct HttpResponseInfo
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void BSPlatform_BSModsManager_OnFollow(BSModsManager* a_self, unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, HttpResponseInfo* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(a_self->pParent, aOperationId);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (arHttpResponseInfo->type != 0x199 || arHttpResponseInfo->sub != 0x3300) {
                result = BSPlatform_GetBNetResult(aeErrorCode);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(a_self->pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnFollow

// @f4 0x1425835e0  bsplatform/BSModsManager.cpp:1464
namespace ns_BSPlatform_BSModsManager_OnUnfollow {
namespace BSPlatform
{
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestManager
{
    RequestRegistry* registry;
};
struct RequestStatus
{
    int32_t httpStatus;
    int32_t serviceCode;
};

void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult BSPlatform_GetBNetResult(const ResultPayload* payload);
void BSPlatform_BSBethesdaPlatform_DeleteRequest(RequestRegistry* registry, RequestId request);

void BSPlatform_BSModsManager_OnUnfollow(RequestManager* manager, RequestId aOperationId, const RequestEvent*,
    const ResultPayload* aeErrorCode, const RequestStatus* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSPlatform::BSAsyncRequestBase* pendingRequest = BSPlatform_BSBethesdaPlatform_GetRequest(manager->registry, aOperationId);
    if (pendingRequest)
    {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion)
        {
            BSPlatform::BNetResult result = BSPlatform::Success;
            if (arHttpResponseInfo->httpStatus != 400 || arHttpResponseInfo->serviceCode != 0x3301)
            {
                result = BSPlatform_GetBNetResult(aeErrorCode);
            }
            if (completion->callback)
            {
                completion->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager->registry, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnUnfollow

// @f4 0x1425836d0  bsplatform/BSModsManager.cpp:1576
namespace ns_BSPlatform_BSModsManager_OnRateContent {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* pParent;
    void OnRateContent(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSModsManager::OnRateContent(unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(pParent, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(pParent, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnRateContent

// @f4 0x1425837a0  bsplatform/BSModsManager.cpp:1679
namespace ns_BSPlatform_BSModsManager_OnFlagContent {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequestBase();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct LocalBSAsyncRequest : LocalBSAsyncRequestBase
{
    virtual ~LocalBSAsyncRequest();
    Callback callback;
};

typedef LocalBSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor[];
extern "C" const unsigned char BSPlatform_BSAsyncRequest[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(unsigned long long id, void* response, void* extra);
extern "C" LocalBSAsyncRequestBase* BSPlatform_BSBethesdaPlatform_GetRequest(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult BSPlatform_GetBNetResult(void* response);
extern "C" void BSPlatform_BSBethesdaPlatform_DeleteRequest(void* manager, unsigned long long id);

struct BSModsManager
{
    void* manager;
    void OnFlagContent(unsigned long long a_id, void* a_unused, void* a_response, void* a_extra);
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void BSModsManager::OnFlagContent(unsigned long long aOperationId, void* aVoid,
                 void* aeErrorCode, void* arHttpResponseInfo)
{
    BSPlatform_BSBNetLogger_SubmitResponseForLogging_HttpResponseInfo(aOperationId, aeErrorCode, arHttpResponseInfo);
    LocalBSAsyncRequestBase* base = BSPlatform_BSBethesdaPlatform_GetRequest(manager, aOperationId);
    if (base) {
        ResultRequest* request = (ResultRequest*)RTDynamicCast(base, 0, BSPlatform_BSAsyncRequestBase_RTTI_Type_Descriptor,
                                                              (const void*)BSPlatform_BSAsyncRequest, 0);
        if (request) {
            BSPlatform::BNetResult result = BSPlatform_GetBNetResult(aeErrorCode);
            if (request->callback) {
                request->callback(result, aOperationId);
            }
        }
        BSPlatform_BSBethesdaPlatform_DeleteRequest(manager, aOperationId);
    }
}
}   // namespace ns_BSPlatform_BSModsManager_OnFlagContent

// @f4 0x142583870  bsplatform/BSModsManager.cpp:1790
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSModsManager_OnGetAuthoredContentList {
#define _VARIADIC_MAX 10   // the game's std::function has ten _Nil slots

// BSTArray.h does not declare these constructors and destructors yet.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);                 // BSTArrayBase::~BSTArrayBase

struct HeapAllocatorPart : BSTArrayHeapAllocator
{
    HeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~HeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};
struct BasePart : BSTArrayBase
{
    BasePart() { BSTArrayBase_ctor(this); }
    ~BasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public HeapAllocatorPart, public BasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int Add(T&& arItem);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

namespace bnet {

enum BNetError : unsigned __int64 { BNET_OK };   // only "no error" (0) is used here

class HttpResponseInfo;

class UgcContent
{
public:
    char cUnknown[0xbfe0];   // layout not modelled: only the size is used here
};

template <class T>
class UniquePtr
{
public:
    T* operator->() const { return m_ptr; }
    operator bool() const { return m_ptr != 0; }

    T* m_ptr;
    void (*m_deleter)(T*);
};

namespace _impl {

template <class T> class StdAllocator;

template <class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
    T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};

}   // namespace _impl

class UgcPagedContentListResult
{
public:
    UniquePtr<_impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > > m_content;   // guessed name
};

}   // namespace bnet

namespace BSPlatform {

enum BNetResult { BNET_RESULT_OK = 0 };   // only success (0) is named here

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSUserContent
{
public:
    BSUserContent(const bnet::UgcContent& arContent);
    ~BSUserContent();

    char cUnknown[0x158];   // layout not modelled
};

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    Callback kCallback;   // guessed name
};

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 aOperationId);
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSModsManager;
public:
    unsigned char ucUnknown08;   // meaning unknown: singleton base byte
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                         const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSBNetAccountManager;

class BSModsManager
{
    void OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

typedef BSAsyncRequest<std::function<void (BNetResult, unsigned __int64,
                                           const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> >
    UserContentListRequest;

// src: PC_PDB_2019 0x142583870
void BSModsManager::OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                             bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                             bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest)
        return;

    UserContentListRequest* pRequest = dynamic_cast<UserContentListRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
        if (eResult == BNET_RESULT_OK && aspResult && aspResult->m_content) {
            for (bnet::UgcContent* pContent = aspResult->m_content->begin();
                 pContent != aspResult->m_content->end(); ++pContent) {
                if (pParent->bEditor || IsValidForCurrentPlatform(*pContent))
                    contentList.Add(BSUserContent(*pContent));
            }
        }
        if (pRequest->kCallback)
            pRequest->kCallback(eResult, aOperationId, contentList);
    }
    pParent->DeleteRequest(aOperationId);
}

}   // namespace BSPlatform
}   // namespace ns_BSPlatform_BSModsManager_OnGetAuthoredContentList
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142593050
namespace ns_bnet_Callback_scalar_deleting_dtor_UgcContent_25 {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}

struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593050
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UgcContent_25

// @f4 0x1425930e0
namespace ns_bnet_Callback_scalar_deleting_dtor_FileChunk {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425930e0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_FileChunk

// @f4 0x142593170
namespace ns_bnet_Callback_scalar_deleting_dtor_UgcChunkUploadResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593170
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UgcChunkUploadResult

// @f4 0x142593200
namespace ns_bnet_Callback_scalar_deleting_dtor_UniquePtr_UgcContent {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593200
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UniquePtr_UgcContent

// @f4 0x142593290
namespace ns_bnet_Callback_scalar_deleting_dtor_UgcCreationResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593290
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UgcCreationResult

// @f4 0x142593320
namespace ns_bnet_Callback_scalar_deleting_dtor_UgcListCategoriesResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593320
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UgcListCategoriesResult

// @f4 0x1425933b0
namespace ns_bnet_Callback_scalar_deleting_dtor_UgcPagedContentListResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425933b0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_UgcPagedContentListResult

// @f4 0x142593440
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t bnet_BaseCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSModsManager(void** self, uint32_t flags) {
    *self = bnet_BaseCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_bnet_std_BSModsManager

// @f4 0x142593490
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_10_16 {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593490
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_10_16

// @f4 0x142593520
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593520
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x1425935b0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_BSModsManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425935b0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_FileChunk_BSModsManager

// @f4 0x142593640
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcChunkUploadResult {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593640
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcChunkUploadResult

// @f4 0x1425936d0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcContent_BSModsManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425936d0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcContent_BSModsManager

// @f4 0x142593760
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult_BSModsManager {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
class UgcCreationResult;
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(UniquePtr&& o) : m_ptr(o.m_ptr), m_deleter(o.m_deleter) { o.m_ptr = 0; o.m_deleter = 0; }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    void* bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult(unsigned int auiFlags);
    L* m_listener;   // 458
    void* m_fct;     // 460
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo>, BSPlatform::BSModsManager> UgcCallbackBind;

// src: PC_PDB_2019 0x142593760 (CallbackBind::`scalar deleting destructor')
template <>
void* UgcCallbackBind::bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult(unsigned int auiFlags) {
    this->UgcCallbackBind::~CallbackBind();
    if (auiFlags & 1)
        UgcCallbackBind::operator delete(this);
    return this;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcCreationResult_BSModsManager

// @f4 0x1425937f0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcListCategoriesResult_BSModsManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425937f0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcListCategoriesResult_BSModsManager

// @f4 0x142593880
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcPagedContentListResult_BSModsManager {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x142593880
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_UgcPagedContentListResult_BSModsManager

// @f4 0x142593910
namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Container {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container* bnet_impl_FixedString_scalar_deleting_dtor_10(Container* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_10

// @f4 0x142593990
namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_32 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Container {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container* bnet_impl_FixedString_scalar_deleting_dtor_32(Container* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_32

// @f4 0x142593a10
namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_64 {
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void* pBlock);   // allocator's deallocate entry
extern unsigned char MemoryManager_Instance_cbuffer[];                 // memory manager instance
extern unsigned MemoryManager_Instance_uiinitFence;                        // memory manager init fence

void MemoryManager_Deallocate(void* pManager, void* pBlock, bool bFree);
void MemoryManager_UpdateInitState(void* pManager, unsigned* pFence);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    DynamicBuffer m_dynamicBuffer;

    FixedString* bnet_impl_FixedString_scalar_deleting_dtor_64(int a2);
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
FixedString64* FixedString64::bnet_impl_FixedString_scalar_deleting_dtor_64(int a2)
{
    if (m_dynamicBuffer._Myfirst != nullptr)
    {
        m_dynamicBuffer._Orphan_all();
        bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer._Myfirst);
        m_dynamicBuffer._Myfirst = nullptr;
        m_dynamicBuffer._Mylast = nullptr;
        m_dynamicBuffer._Myend = nullptr;
    }
    if ((a2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_64

// @f4 0x142593a90
namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_128 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Container {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container* bnet_impl_FixedString_scalar_deleting_dtor_128(Container* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_bnet_impl_FixedString_scalar_deleting_dtor_128

// @f4 0x142593b10
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_15[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSModsManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_15;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSStringT_BSModsManager

// @f4 0x142593b60
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSModsManager {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_14[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSModsManager(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSModsManager(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_14;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_BSUserContent_BSModsManager

// @f4 0x142593bb0
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_13[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSModsManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_13;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_BSModsManager

// @f4 0x142593c00
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_12[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSModsManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_12;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_char_BSModsManager

// @f4 0x142593c50
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_11[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSModsManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_11;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSModsManager

// @f4 0x142593ca0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_15[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_15;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager

// @f4 0x142593cf0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_14[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_14;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_2

// @f4 0x142593d40
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_3 {
struct UserContentCallback
{
    const void* const* vtable;
};

struct MemoryManager;
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_13[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

UserContentCallback* std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_3(UserContentCallback* callback, uint32_t deletionFlags)
{
    callback->vtable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_13;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callback, false);
    }
    return callback;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x142593d90
#pragma push_macro("_VARIADIC_MAX")
namespace ns_std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSModsManager {
#define _VARIADIC_MAX 10

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSPlatform
{
    enum BNetResult
    {
    };
}

// The stored callable of a std::function<void(BSPlatform::BNetResult, uint64_t)> that lives on the game heap.
class NetResultCallback : public std::_Func_base<void, BSPlatform::BNetResult, uint64_t>
{
public:
    NetResultCallback* std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSModsManager(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
NetResultCallback* NetResultCallback::std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSModsManager(uint32_t flags)
{
    this->std::_Func_base<void, BSPlatform::BNetResult, uint64_t>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Pmf_wrap_BSModsManager
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142593de0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_12[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSModsManager_3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_12;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x142593e30
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_12[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_4(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_12;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x142593f00  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_Add_BSModsManager {
template<class T,int Limit> class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int> class Policy> class BSStringT : public Policy<T,Limit> {
public:
    T* pString;
    unsigned short sLen,sMaxLen;
    ~BSStringT();
};
template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);
};
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// Hands the array's allocator to the untyped base for the length of one call.
struct HeapAllocatorFunctorABI {
    HeapAllocatorFunctorABI(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~HeapAllocatorFunctorABI() { vtable = BSTArrayBase_IAllocatorFunctor_vftable; }

    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
namespace BSPlatform {
class BNetImage { public: BSStringT<char,-1,DynamicMemoryManagementPol> sImageURL; unsigned __int64 uiImageSize; };
enum BNetPlatform { UNKNOWN_PLATFORM };
class BSUserContent {
public:
    enum DLC { UNKNOWN_DLC };
    struct ReleaseNote;
    bool bIsBrief;
    BSStringT<char,-1,DynamicMemoryManagementPol> sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId;
    bool bIsPublished,bIsPublic,bIsWIP;
    BSStringT<char,-1,DynamicMemoryManagementPol> sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    unsigned __int64 uiFileSize;
    float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BSTArray<BNetPlatform> Platforms;
    BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol> > Categories,RequiredMods;
    BSTArray<DLC> RequiredDLC;
    BSTArray<ReleaseNote> ReleaseNotes;
    BSUserContent(const BSUserContent& other);
    ~BSUserContent();
};
}
// src: PC_PDB_2019 0x142593f00
template<>
unsigned int BSTArray<BSPlatform::BSUserContent,BSTArrayHeapAllocator>::Add(BSPlatform::BSUserContent&& amValue) {
    unsigned int index;
    {
        HeapAllocatorFunctorABI allocator(this);
        index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator),capacity,sizeof(BSPlatform::BSUserContent));
    }
    BSPlatform::BSUserContent* ploc=static_cast<BSPlatform::BSUserContent*>(data)+index;
    new(ploc) BSPlatform::BSUserContent(static_cast<BSPlatform::BSUserContent&&>(amValue));
    return index;
}

}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_Add_BSModsManager

// @f4 0x142593f90  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:88
namespace ns_bnet_UgcCreationInfo_AddCategory {
// src: reasoned names for the logging controls and string length routine
extern "C"
{
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
}

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager : std::_Container_base0
{
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
// src: PC_PDB_2019 0x142577820
class BdkMemoryLogT;
enum LoggerSeverity
{
    kWarning = 4 // src: reasoned name for the null-string diagnostic severity
};

class Logger
{
public:
    template <class Sink>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: PC_PDB_2019 0x142593f90
template <class T>
class StdAllocator;

namespace _detail
{
// src: PC_PDB_2019 0x142594c00
template <class Char, size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString
{
public:
    explicit FixedString(const Char* text) : m_length(0)
    {
        m_buffer[0] = Char();
        m_block.Clear();
        Append(text);
    }

    ~FixedString() {}

private:
    void Append(const Char* text)
    {
        if (!text)
        {
            if (LogNull && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>(kWarning, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        else
        {
            Append(text, bnet_impl_StringUtil_CodePointLength_char(text));
        }
    }

    void Append(const Char* text, size_t length);

    // src: reasoned names for the string bounds, overflow state and inline buffer
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager m_block;
    size_t m_length;
    Char m_buffer[Capacity];
};
}

template <size_t Capacity, bool AllowOverflow, bool LogNull, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator>
{
    typedef _detail::FixedString<char, Capacity, AllowOverflow, LogNull, Allocator> Base;

public:
    explicit FixedString(const char* text) : Base(text) {}
};

// src: PC_PDB_2019 0x14259a530
template <class T, size_t Capacity, bool AllowOverflow, class Allocator>
class FixedVector
{
public:
    void push_back(T&& value);

private:
    // src: reasoned names for the vector bounds, overflow state and inline storage
    T* m_begin;
    T* m_end;
    T* m_capacityEnd;
    void* m_allocation;
    typename ::std::aligned_storage<sizeof(T) * Capacity, __alignof(T)>::type m_buffer;
};
}

enum Platform : int; // src: PC_PDB_2019 0x142593f90

template <class T, bool>
class Optional
{
    // src: reasoned names for the presence flag and value
    bool m_hasValue;
    T m_value;
};

// src: PC_PDB_2019 0x142593f90
class UgcCreationInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::StdAllocator<char> CharAllocator;
    typedef _impl::FixedString<64, true, true, CharAllocator> CategoryString;
    typedef _impl::FixedString<10, true, true, CharAllocator> ModString;
    typedef _impl::FixedString<32, true, true, CharAllocator> DlcString;

    _impl::FixedString<128, true, true, CharAllocator> m_title;
    _impl::FixedString<512, true, false, CharAllocator> m_description;
    bool m_notesSet;
    _impl::FixedString<256, true, true, CharAllocator> m_notes;
    _impl::FixedVector<CategoryString, 40, true, _impl::StdAllocator<CategoryString>> m_categories;
    bool m_langSet;
    _impl::FixedString<50, true, true, CharAllocator> m_lang;
    bool m_productNameSet;
    _impl::FixedString<128, true, true, CharAllocator> m_productName;
    _impl::FixedVector<Platform, 10, true, _impl::StdAllocator<Platform>> m_platforms;
    _impl::FixedVector<ModString, 16, true, _impl::StdAllocator<ModString>> m_requiredMods;
    _impl::FixedVector<DlcString, 16, true, _impl::StdAllocator<DlcString>> m_requiredDlcs;
    Optional<bool, true> m_wip;
    Optional<bool, true> m_cc_isCreationClubContent;
    Optional<bool, true> m_isBundle;
    _impl::FixedString<96, true, true, CharAllocator> m_cc_authorEmail;
};

// src: PC_PDB_2019 0x142593f90
void UgcCreationInfo::AddCategory(const char* category)
{
    m_categories.push_back(CategoryString(category));
}
}
}   // namespace ns_bnet_UgcCreationInfo_AddCategory
