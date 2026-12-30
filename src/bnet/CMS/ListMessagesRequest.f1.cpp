// Functions of bnet/CMS/ListMessagesRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x142693d80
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
    uint64_t f8;
    uint64_t f10;
    uint64_t f18;
    uint8_t rest[0x1568];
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

struct BNetParseCtx {
    const char* name;
    void* json;
    uint64_t* errCode;
    BNetErrorBuf* errBuf;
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
void bnet_HttpRequest_SetResponseInfo_CMS(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
extern uint8_t bnet_CMS_Converter_ConvertMessage;
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_CMS_Message_5(BNetScopedData* self, void* ptr) throw(...);
void bnet_ConversionUtil_ConvertArrayT_operator_call_CMS_Message_5_2(BNetParseCtx* ctx, const char* key, void* converter, void* dst, bool flag);
void bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_5(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_CMS_Message_5(this, p);
}

static inline BNetPayload* AllocPayload() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetPayload));
    if (mem) {
        BNetPayload* p = static_cast<BNetPayload*>(mem);
        p->f0 = 0;
        p->f8 = 0;
        p->f10 = 0;
        p->f18 = 0;
        return p;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_CMS(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetScopedData holder(AllocPayload());
    uint64_t parseErr = 0;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    void* json = bnet_HttpResponse_GetData(resp);
    BNetParseCtx ctx;
    ctx.name = "ConvertMessageList";
    ctx.json = json;
    ctx.errCode = &parseErr;
    ctx.errBuf = &errBuf;
    BNetPayload* payload = holder.ptr;
    bnet_ConversionUtil_ConvertArrayT_operator_call_CMS_Message_5_2(&ctx, "platform.response", &bnet_CMS_Converter_ConvertMessage, payload, false);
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
