// Functions of bnet/VCCS/Wallet/BalanceRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include "shared/BNetHttpResponse.h"

// @f4 0x142684ef0
namespace ns_bnet_VCCS_Wallet_BalanceRequest_ctor_char {
extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}

struct VccsUrlString {
    char* ptr;
    char* end;
    char* cap;
    uint64_t pad;
    char inlineBuf[0xFB0];

    ~VccsUrlString() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            end = 0;
            cap = 0;
        }
    }

    const char* c_str() const {
        return (cap == ptr) ? inlineBuf : ptr;
    }
};

VccsUrlString bnet_VCCS_Wallet_BuildUrl(const void* a1);

struct _bnet_HttpRequest_ctor_Balance {
    _bnet_HttpRequest_ctor_Balance(int method, const void* a2, const char* url, int a4, const void* a5, bool a6);
    virtual ~_bnet_HttpRequest_ctor_Balance();
};

class BaseHttpRequest {
public:
    void AddVCCSPlatform();
};

void bnet_BaseHttpRequest_AddBNETKey(void* self);
void bnet_BaseHttpRequest_AddUserToken_User(void* self, const void* a1);
void bnet_BaseHttpRequest_AddFingerprint(void* self);

namespace bnet {
namespace VCCS {
namespace Wallet {

// src: RTTI 0x142684ef0
class BalanceRequest : public _bnet_HttpRequest_ctor_Balance {
public:
    virtual ~BalanceRequest();
    BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5);
};

BalanceRequest::BalanceRequest(const void* a1, const void* a2, const void* a3, const void* a4, const void* a5)
    : _bnet_HttpRequest_ctor_Balance(10, a2, bnet_VCCS_Wallet_BuildUrl(a4).c_str(), 0, a5, false)
{
    (void)a3;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddUserToken_User(this, a1);
    reinterpret_cast<BaseHttpRequest*>(this)->AddVCCSPlatform();
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}
}
}
}   // namespace ns_bnet_VCCS_Wallet_BalanceRequest_ctor_char

// @f4 0x142684ff0
namespace ns_bnet_VCCS_Wallet_BalanceRequest_ctor_Currency {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// src: BuildWalletBalancePath return type and the layout of its path storage.
class DynFixedString
{
public:
    ~DynFixedString()
    {
        if (heapBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacityEnd = 0;
        }
    }

    const char* c_str() const
    {
        return heapCapacityEnd == heapBegin ? inlineText : heapBegin;
    }

private:
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    __declspec(align(16)) char inlineText[4016];
};

// src: Wallet balance path builder symbol.
DynFixedString BuildWalletBalancePath(int walletId);

// src: HTTP request constructor symbol.
struct CbBase;

// src: Base HTTP request platform header symbol.
class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
    void AddVCCSPlatform();
};

namespace bnet
{
class HttpResponseInfo;

template <class T>
class UniquePtr;

template <class Result, class Response>
class Callback;

// src: HTTP request constructor symbol.
template <class ResponseCallback>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* path,
                unsigned int flags, const CbBase& callback, bool useCache);
    virtual ~HttpRequest();
};

namespace CCS
{
namespace Wallet
{
class Balance;
}
}

namespace VCCS
{
namespace Wallet
{
typedef HttpRequest<Callback<UniquePtr<CCS::Wallet::Balance>, HttpResponseInfo> > BalanceHttpRequest;

// src: RTTI and the wallet balance constructor overload.
class BalanceRequest : public BalanceHttpRequest
{
public:
    BalanceRequest(const void* requestOptions, const void* context, const void*,
                   int walletId, const CbBase& callback);
    virtual ~BalanceRequest();
};
}
}
}

void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* request);
void bnet_BaseHttpRequest_AddUserToken_User(BaseHttpRequest* request, const void* requestOptions);
void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* request);

// src: RTTI and the wallet balance constructor overload.
bnet::VCCS::Wallet::BalanceRequest::BalanceRequest(const void* requestOptions, const void* context,
                                                   const void*, int walletId,
                                                   const CbBase& callback)
    : BalanceHttpRequest(10, context, BuildWalletBalancePath(walletId).c_str(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddUserToken_User(this, requestOptions);
    AddVCCSPlatform();
    bnet_BaseHttpRequest_AddFingerprint(this);
}
}   // namespace ns_bnet_VCCS_Wallet_BalanceRequest_ctor_Currency

// @f4 0x142685430
namespace ns_bnet_VCCS_Wallet_BalanceRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetPayload {
    uint64_t f0;
    volatile uint64_t f8;
    volatile uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint8_t f28;
    uint8_t pad29[0x4f];
    uint32_t f78;
    uint32_t f7c;

    BNetPayload() {
        f8 = 0;
        f10 = 0;
        f18 = 0;
        f20 = 0;
        f28 = 0;
        f10 = f8;
        f78 = 0;
    }
};

struct BNetScopedData {
    BNetPayload* ptr;
    void (*deleter)(void*);

    BNetScopedData(BNetPayload* p);
    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData data;
    uint64_t statusCode;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo_Balance(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToVCCSError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance(BNetScopedData* self, void* ptr) throw(...);
void bnet_VCCS_Wallet_Converter_ConvertBalance(void* node, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_Balance(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_VCCS_Wallet_Balance(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance(this, p);
}

static __forceinline BNetPayload* AllocPayload() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetPayload));
    if (mem) {
        return new (mem) BNetPayload();
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_Balance(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToVCCSError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData holder(AllocPayload());
    uint64_t parseErr;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload* payload = holder.ptr;
    bnet_VCCS_Wallet_Converter_ConvertBalance(node, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_VCCS_Wallet_BalanceRequest_ApplyResponse
