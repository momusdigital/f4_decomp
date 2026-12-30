// Functions of bsplatform/BSCoreServicesManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include "shared/CallbackCapture.h"
#include "shared/CallbackImpl.h"
#include "shared/CallbackOwner.h"
#include "shared/CallbackStub.h"
#include "shared/DeleterPtrStub.h"
#include "shared/MovePair.h"
#include "BSTArray_inst.h"

// @f4 0x1425da080  bsplatform/BSCoreServicesManager.cpp:59
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}

// @f4 0x1425da0a0  bsplatform/BSCoreServicesManager.cpp:66
namespace ns_BSPlatform_BSCoreServicesManager_dtor {
struct TriggerEnterEventSink;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct BSCoreServicesManager
{
    uint64_t unk00;
    uint32_t count;
    uint32_t unk0c;
    void* payload;
};

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*,TriggerEnterEventSink*,int);

void BSPlatform_BSCoreServicesManager_dtor(BSCoreServicesManager* object)
{
    uint32_t* countSlot = &object->count;
    *countSlot = 0;
    void* payload = object->payload;
    if (payload != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (TriggerEnterEventSink*)payload, false);
        object->payload = 0;
    }
}
}   // namespace ns_BSPlatform_BSCoreServicesManager_dtor

// @f4 0x1425da110  bsplatform/BSCoreServicesManager.cpp:74
// The caller's object as this setter sees it.
struct ValueHolder {
    void *unk000;     // +0x00
    uint32_t unk008;  // +0x08
};

void BSPlatform_BSCoreServicesManager_Initialize(ValueHolder *self, uint32_t value)
{
    self->unk008 = value;
}

// @f4 0x1425da120  bsplatform/BSCoreServicesManager.cpp:82
// src: REASONED sets the field to the observed constant.
void BSPlatform_BSCoreServicesManager_Shutdown(uint32_t* fields) {
    fields[2] = 0x0;
}

// @f4 0x1425da130  bsplatform/BSCoreServicesManager.cpp:90
// Does nothing (an empty override or callback).
void BSPlatform_BSCoreServicesManager_Update()
{
}

// @f4 0x1425da140  bsplatform/BSCoreServicesManager.cpp:99
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSCoreServicesManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}

// @f4 0x1425da280  bsplatform/BSCoreServicesManager.cpp:157
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCoreServicesManager_GetMOTDAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_char[];
extern const char str_bnet_CMS_ListMessages[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSCoreServicesManager_OnGetMOTD();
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

typedef std::function<void(BNetResult, uint64_t, const char*)> LocalFn;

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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_char; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_CMS_ListMessages(int32_t env, int32_t mode, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint64_t GetMOTDAsync(Fn_t aCallback);
};

// Submits GetMOTDAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da280
uint64_t BSCoreServicesManager::GetMOTDAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp asyncProxy = bnet_CMS_ListMessages(iEnv, 1, CallbackBind_t(this, (void(*)())BSPlatform_BSCoreServicesManager_OnGetMOTD));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_CMS_ListMessages);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCoreServicesManager_GetMOTDAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425da4b0  bsplatform/BSCoreServicesManager.cpp:222
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* logger, const char* text, int32_t level);
extern "C" const char str_empty[];

// A record whose enabled flag decides whether a name is reported.  src: reasoned name.
struct ReportRecord {
    uint32_t identity;   // +0x00
    uint32_t flags;      // +0x04
    uint16_t slot;       // +0x08
    uint8_t enabled;     // +0x0a
};

// The source of a report: the record to inspect and an optional name.  src: reasoned name.
struct ReportSource {
    ReportRecord* record;   // +0x00
    uint64_t reserved;      // +0x08
    const char* name;       // +0x10
};

// Reports the source name through the logger, or a dot when no name is given.  src: reasoned name.
extern "C" int32_t BSPlatform_BSCoreServicesManager_GetMOTDCached(ReportSource* source, void* logger)
{
    const char* label = str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(logger, label, 0);

    ReportRecord* record = source->record;
    if (record == nullptr || record->enabled == 0)
        return 6;

    if (source->name != nullptr)
        label = source->name;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(logger, label, 0);
    return 0;
}

// @f4 0x1425da620  bsplatform/BSCoreServicesManager.cpp:286
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSPlatform_BSAsyncRequestBase_vftable[];
extern void* BSPlatform_BSAsyncRequest_vftable_BSExternalServerStatusInfo[];
extern const char str_bnet_Status_GetExtServerStatus[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus();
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

typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> LocalFn;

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
    LocalFn&& SetVtbl(LocalFn&& arCb) { vtbl = BSPlatform_BSAsyncRequest_vftable_BSExternalServerStatusInfo; return std::move(arCb); }
    BSAsyncRequest(const AsyncOp& arOp, LocalFn&& arCb)
        : BSAsyncRequestBase(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind CallbackBind_t;
typedef BSPlatform::LocalFn Fn_t;
extern BSPlatform::AsyncOp bnet_Status_GetExtServerStatus(int32_t env, const BSPlatform::BaseCallback& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform* pPlatform;
    int32_t iEnv;
    uint64_t GetExternalServerStatusAsync(Fn_t aCallback);
};

// Submits GetExternalServerStatusAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da620
uint64_t BSCoreServicesManager::GetExternalServerStatusAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp asyncProxy = bnet_Status_GetExtServerStatus(iEnv, CallbackBind_t(this, (void(*)())BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest* pReq = new BSAsyncRequest(asyncProxy, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, str_bnet_Status_GetExtServerStatus);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCoreServicesManager_GetExternalServerStatusAsync
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425da9a0  bsplatform/BSCoreServicesManager.cpp:312
#pragma push_macro("creationClubService")
#pragma push_macro("freeStringStorage")
#pragma push_macro("modsService")
#pragma push_macro("orphanStringIterators")
namespace ns_BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus {
#define creationClubService str_CreationClub
#define modsService str_Mods
#define orphanStringIterators imp_Orphan_all_Container_base0_std_QEAAXXZ
#define freeStringStorage bnet_impl_detail_ToValue_ctor_helper
extern const char creationClubService[], modsService[];
extern void (*orphanStringIterators)(std::_Container_base0*);
extern void (*freeStringStorage)(void*);
namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N> class FixedString : public std::_Container_base0 {
public:
    char* first;
    char* last;
    char* limit;
    size_t length;
    char buffer[N];
    const char* c_str() const { return (limit - first) == 0 ? buffer : first; }
    __forceinline ~FixedString() {
        if (first) {
            orphanStringIterators(this);
            freeStringStorage(first);
            first = 0; last = 0; limit = 0;
        }
    }
};
namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        enum Value { kUnknown = 2 };
        FixedString<56> service;
        Value status;
        FixedString<64> description;
        StatusEntry(const StatusEntry&);
    };
    StatusEntry* first;
    StatusEntry* last;
    StatusEntry* limit;
    size_t count;
    StatusEntry buffer[1];
    const StatusEntry* begin() const { return first == last ? buffer : first; }
};
}
}

namespace BSPlatform {
enum BNetResult { kSuccess = 0 };
struct BSExternalServerStatusInfo {
    enum Status { kUnknown = 2 };
    Status creationClub;
    Status mods;
};
BNetResult GetBNetResult(bnet::BNetError);
BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value);
class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t, bnet::BNetError, const bnet::HttpResponseInfo&);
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
class BSBethesdaPlatform {
    friend class BSCoreServicesManager;
    BSAsyncRequestBase* GetRequest(uint64_t) const;
public:
    bool DeleteRequest(uint64_t);
};
class BSCoreServicesManager {
    BSBethesdaPlatform* pParent;
    void OnGetExternalServerStatus(uint64_t, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&&, bnet::BNetError, const bnet::HttpResponseInfo&);
};

// src: symbol map
void BSCoreServicesManager::OnGetExternalServerStatus(uint64_t aOperationId, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&& aupResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* base = pParent->GetRequest(aOperationId);
    if (base) {
        typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> Callback;
        BSAsyncRequest<Callback>* request = dynamic_cast<BSAsyncRequest<Callback>*>(base);
        if (request) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSExternalServerStatusInfo statusInfo = { BSExternalServerStatusInfo::kUnknown, BSExternalServerStatusInfo::kUnknown };
            if (aupResult.m_ptr && result == kSuccess) {
                typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
                size_t count = aupResult.m_ptr->count;
                const Entry* it = aupResult.m_ptr->begin();
                const Entry* end = it + count;
                for (; it != end; ++it) {
                    Entry status(*it);
                    if (!_stricmp(creationClubService, status.service.c_str()))
                        statusInfo.creationClub = GetBNetExtServerStatus(status.status);
                    else if (!_stricmp(modsService, status.service.c_str()))
                        statusInfo.mods = GetBNetExtServerStatus(status.status);
                }
            }
            if (request->callback)
                request->callback(result, aOperationId, statusInfo);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace ns_BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus
#pragma pop_macro("creationClubService")
#pragma pop_macro("freeStringStorage")
#pragma pop_macro("modsService")
#pragma pop_macro("orphanStringIterators")

// @f4 0x1425dad40  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_lambda_b868380e {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_b868380e[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_b868380e;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct(Func* self, const void* _Func) {
    self->Func::Func(_Func);
    return self;
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_char_ctor_lambda_b868380e

// @f4 0x1425dae10  VC/functional:673
namespace ns_std_function_ctor_lambda_d63480f7 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* cbuffer, uint32_t* fence);
void* MemoryManager_Allocate(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t std_Func_impl_vftable_lambda_d63480f7[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    FuncImpl* p = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = std_Func_impl_vftable_lambda_d63480f7;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct(Func* self, const void* _Func) {
    self->Func::Func(_Func);
    return self;
}
}   // namespace ns_std_function_ctor_lambda_d63480f7

// @f4 0x1425daf20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager {
extern "C" {
    void bnet_impl_Memory_Deleter_CMS_BSCoreServicesManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_CMS_BSCoreServicesManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager

// @f4 0x1425daf80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager {
// src: PC_PDB_2019 0x1425daf80
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_CMS;
void bnet_Callback_ctor_CMS(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_CMS(this, &source);
		vtable = &bnet_CallbackBind_vftable_CMS;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager

// @f4 0x1425db020  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
void* bnet_impl_Memory_New_CMS_Message_BSCoreServicesManager(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CMS_Message_BSCoreServicesManager(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CMS_Message_BSCoreServicesManager(self, value);
    return self;
}

// @f4 0x1425db050  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:66
namespace ns_bnet_impl_UniquePtrFactory_Create_Status {
extern "C" {
    void bnet_impl_Memory_Deleter_Status_ExtServerStatusResult_BSCoreServicesManager(void*);
    bool bnet_impl_OnAssertFail(const char*, const char*, const char*, int);
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
}

struct UniquePtr {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (bnet_impl_OnAssertFail("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr();
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Status(void* ptr) {
    return UniquePtr(ptr, &bnet_impl_Memory_Deleter_Status_ExtServerStatusResult_BSCoreServicesManager);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_Status

// @f4 0x1425db0b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3 {
// src: PC_PDB_2019 0x1425db0b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Status;
void bnet_Callback_ctor_Status(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return bnet_impl_Memory_s_allocator((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Status(this, &source);
		vtable = &bnet_CallbackBind_vftable_Status;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr bnet_impl_UniquePtrFactory_Create_Status(BoundCallback *object);

UniquePtr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3(const BoundCallback &arg1)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(arg1);
	return bnet_impl_UniquePtrFactory_Create_Status(object);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3

// @f4 0x1425db150  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackFactory.h:112
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_Status(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4(void* self, void* arg1, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2(arg1, arg1, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_Status(self, value);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4

// @f4 0x1425db1c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_CMS {
template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

void bnet_Callback_DefaultData_CMS(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_CMS

// @f4 0x1425db210  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:198
namespace ns_bnet_Callback_DefaultData_Status {
// src: PC_PDB_2019 0x1425db210
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_Status(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_Status

// @f4 0x1425db260  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_CMS {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_CMS(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Callback_UniquePtr_FixedVector_CMS

// @f4 0x1425db290  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_UniquePtr_Status_ExtServerStatusResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_UniquePtr_Status_ExtServerStatusResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_UniquePtr_Status_ExtServerStatusResult

// @f4 0x1425db2c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_CMS_BSCoreServicesManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_CMS_BSCoreServicesManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_CMS_BSCoreServicesManager

// @f4 0x1425db2f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:734
namespace ns_bnet_impl_Memory_Delete_Status_ExtServerStatusResult_BSCoreServicesManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Delete_Status_ExtServerStatusResult_BSCoreServicesManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Delete_Status_ExtServerStatusResult_BSCoreServicesManager

// @f4 0x1425db320  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_CMS {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_CMS(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_CMS

// @f4 0x1425db350  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_UniquePtr_Status_ExtServerStatusResult {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_UniquePtr_Status_ExtServerStatusResult(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_UniquePtr_Status_ExtServerStatusResult

// @f4 0x1425db380  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_CMS_BSCoreServicesManager {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void bnet_impl_Memory_Deleter_CMS_BSCoreServicesManager(RuntimeObjectForRelease* ptr) {
    if (ptr) {
        ptr->Destroy(false);
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_CMS_BSCoreServicesManager

// @f4 0x1425db3b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:522
namespace ns_bnet_impl_Memory_Deleter_Status_ExtServerStatusResult_BSCoreServicesManager {
// Object with a virtual destructor, allocated through the library's allocator hooks.
class HookedObject
{
public:
    virtual ~HookedObject();
};

// The library's free hook.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// Destroys the object and returns its memory through the free hook.
void bnet_impl_Memory_Deleter_Status_ExtServerStatusResult_BSCoreServicesManager(HookedObject* ptr)
{
    if (ptr)
    {
        ptr->~HookedObject();
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }
}
}   // namespace ns_bnet_impl_Memory_Deleter_Status_ExtServerStatusResult_BSCoreServicesManager

// @f4 0x1425db400  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager {
typedef void* (*BNetAllocFn)(size_t);
extern BNetAllocFn bnet_impl_Memory_s_allocator;   // bnet allocation hook

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {
class HttpResponseInfo;
namespace CMS { class Message; }
namespace _impl {
template <class T>
class StdAllocator {
};
template <class T, int N, int G, class A>
class FixedVector {
};
}
template <class T>
class UniquePtr {
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class S>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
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
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
};

template <class CB, class L>
class CallbackBind : public CB {
public:
    CallbackBind(const CallbackBind& other) : CB(other), m_listener(other.m_listener), m_fct(other.m_fct) {}
    virtual ~CallbackBind();
    L* m_listener;    // 458
    void* m_fct;      // 460
};

namespace _impl {
class Memory {
public:
    template <class T, class A>
    static T* New(A arg1);
};
}
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> MessageCallback;
typedef bnet::CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

// src: PC_PDB_2019 0x1425db400
template <>
MessageCallbackBind* bnet::_impl::Memory::New<MessageCallbackBind, const MessageCallbackBind&>(const MessageCallbackBind& arg1) {
    return new (bnet_impl_Memory_s_allocator(sizeof(MessageCallbackBind))) MessageCallbackBind(arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager

// @f4 0x1425db480  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_CMS[];
    extern void* bnet_CallbackBind_vftable_CMS[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_CMS), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_CMS;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2

// @f4 0x1425db530  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3 {
// src: PC_PDB_2019 0x1425db530
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*bnet_impl_Memory_s_allocator)(unsigned int size);
extern void *bnet_CallbackBind_vftable_Status;
void bnet_Callback_ctor_Status(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		bnet_Callback_ctor_Status(this, &source);
		vtable = &bnet_CallbackBind_vftable_Status;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager(const BoundCallback *arg1)
{
	void *ptr = bnet_impl_Memory_s_allocator(0x468);
	return ::new (ptr) BoundCallback(*arg1);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3

// @f4 0x1425db5b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/Memory.h:571
namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4 {
extern "C" {
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t);
    extern void* bnet_Callback_vftable_Status[];
    extern void* bnet_CallbackBind_vftable_Status[];
}

struct Sub1 {
    uint64_t m00;
    Sub1() : m00((uint64_t)-1) {}
};

struct Sub2 {
    uint64_t m00;
    uint8_t m08;
    Sub2() : m00(0), m08(0) {}
};

struct Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    MovePair mp;
    uint64_t p28;
    Sub1 s1;
    uint8_t pad38[8];
    Sub2 s2;
    uint8_t pad50[0x200];
    Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }

    Base(Base& o)
        : vtbl(bnet_Callback_vftable_Status), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct Tail {
    uint64_t q0;
    uint64_t q1;
};

struct CallbackWrapper : public Base {
    Tail tail;

    CallbackWrapper(CallbackWrapper& o)
        : Base(o)
    {
        vtbl = bnet_CallbackBind_vftable_Status;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    CallbackWrapper* MoveClone();
};

CallbackWrapper* CallbackWrapper::MoveClone() {
    return new CallbackWrapper(*this);
}
}   // namespace ns_bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4

// @f4 0x1425db660  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_CMS_Message_BSCoreServicesManager {
// src: PC_PDB_2019 0x1425db660
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

namespace CMS {
class Message;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<CMS::Message, 5, 1, _impl::StdAllocator<CMS::Message> > MessageVector;
typedef Callback<UniquePtr<MessageVector>, HttpResponseInfo> MessageCallback;
typedef CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

template UniquePtr<MessageCallback> UniquePtr<MessageCallbackBind>::StaticCast<MessageCallback, MessageCallbackBind>(
    UniquePtr<MessageCallbackBind>&& ptr,
    void (*newDeleter)(MessageCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_CMS_Message_BSCoreServicesManager

// @f4 0x1425db690  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_CMS_address[];
void bnet_UniquePtr_StaticCast_CMS_Message_BSCoreServicesManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_BSCoreServicesManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_CMS_Message_BSCoreServicesManager(self, input, bnet_impl_Memory_Deleter_Callback_UniquePtr_FixedVector_CMS_address, key, 0);
    return self;
}

// @f4 0x1425db6c0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:221
namespace ns_bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager {
// src: PC_PDB_2019 0x1425db6c0
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(ptr.Release(), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo> ExtServerStatusCallback;
typedef CallbackBind<ExtServerStatusCallback, BSPlatform::BSCoreServicesManager> ExtServerStatusCallbackBind;

template UniquePtr<ExtServerStatusCallback> UniquePtr<ExtServerStatusCallbackBind>::StaticCast<ExtServerStatusCallback, ExtServerStatusCallbackBind>(
    UniquePtr<ExtServerStatusCallbackBind>&& ptr,
    void (*newDeleter)(ExtServerStatusCallback*));

} // namespace bnet
}   // namespace ns_bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager

// @f4 0x1425db6f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:81
extern const char bnet_impl_Memory_Deleter_UniquePtr_Status_ExtServerStatusResult_address[];
void bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(self, input, bnet_impl_Memory_Deleter_UniquePtr_Status_ExtServerStatusResult_address, key, 0);
    return self;
}

// @f4 0x1425db720  VC/xmemory0:22
namespace ns_std_Allocate_lambda_b868380e {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_b868380e(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_b868380e

// @f4 0x1425db790  VC/xmemory0:22
namespace ns_std_Allocate_lambda_d63480f7 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_Allocate_lambda_d63480f7(size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_Allocate_lambda_d63480f7

// @f4 0x1425db850  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_b868380e {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_b868380e;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_b868380e(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_b868380e;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_b868380e

// @f4 0x1425db8d0  VC/functional:516
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_d63480f7;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_BSExternalServerStatusInfo(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_d63480f7;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}

// @f4 0x1425db950  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_b868380e {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_b868380e;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_b868380e(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_b868380e;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_b868380e

// @f4 0x1425db9d0  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_d63480f7 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_d63480f7;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_d63480f7(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_d63480f7;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_d63480f7

// @f4 0x1425dba50  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_b868380e {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_b868380e;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_b868380e(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_b868380e;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_b868380e

// @f4 0x1425dbad0  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_BSExternalServerStatusInfo {
// src: PDB 1.10.155
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> > >

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const unsigned char std_Func_impl_vftable_lambda_d63480f7[];

extern void *MemoryManager_Allocate(void *manager, unsigned int size, unsigned int alignment, unsigned int zeroed); // src: PDB 1.10.155 MemoryManager::Allocate
extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned int *fence); // src: PDB 1.10.155 MemoryManager::UpdateInitState

namespace std {
	__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct FuncImpl {
	const void *vtable;
	void *field08;
	void *field10;
};

struct FuncClass {
	char pad[0x18];
	FuncImpl *impl;
};

struct LambdaVal {
	void *eresult;
	void *arStatusInfoOut;
};

void std_Func_class_Reset_alloc_BSExternalServerStatusInfo(FuncClass *func, LambdaVal *_Val, void *_Ax) // src: PDB 1.10.155
{
	FuncImpl *impl;

	if (MemoryManager_Instance_uiinitFence != 2) {
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}

	impl = (FuncImpl *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, 0);
	if (impl == nullptr) {
		std::_Xbad_alloc();
		__debugbreak();
	}

	impl->vtable = std_Func_impl_vftable_lambda_d63480f7;
	impl->field08 = _Val->eresult;
	impl->field10 = _Val->arStatusInfoOut;
	func->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_BSExternalServerStatusInfo

// @f4 0x1425dbd50  bsplatform/BSAsyncRequest.h:167
#pragma push_macro("_VARIADIC_MAX")
namespace ns_BSPlatform_BSAsyncRequest_ctor_BSExternalServerStatusInfo {
#define _VARIADIC_MAX 10

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { bnet_AsyncOperationProxy_ctor(other); }
    ~AsyncOperationProxy();
private:
    void bnet_AsyncOperationProxy_ctor(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSExternalServerStatusInfo&)> RequestCallback;
// src: PC_PDB_2019 0x1425dbd50
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace ns_BSPlatform_BSAsyncRequest_ctor_BSExternalServerStatusInfo
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425dbe50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_CMS {
// src: PC_PDB_2019 0x1425dbe50
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_CMS;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase {
	__forceinline CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedPtr {
	void *ptr;
	void *deleter;
	OwnedPtr() : ptr(0), deleter(0) {}
	~OwnedPtr();
};

struct Http {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr owned;
	void *field_28;
	Http http;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace ns_bnet_Callback_ctor_CMS

// @f4 0x1425dbfa0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:71
namespace ns_bnet_Callback_ctor_Status {
// src: PC_PDB_2019 0x1425dbfa0
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *bnet_Callback_vftable_Status;
bool bnet_impl_OnAssertFail(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase {
	__forceinline CallbackBase() {}
	virtual ~CallbackBase();
};

struct OwnedPtr {
	void *ptr;
	void *deleter;
	OwnedPtr() : ptr(0), deleter(0) {}
	~OwnedPtr();
};

struct Http {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub : CallbackBase {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr owned;
	void *field_28;
	Http http;

	CallbackStub(const CallbackStub &other);
};

CallbackStub::CallbackStub(const CallbackStub &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (bnet_impl_OnAssertFail(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace ns_bnet_Callback_ctor_Status
