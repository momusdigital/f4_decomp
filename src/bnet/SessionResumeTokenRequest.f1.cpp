// Functions of bnet/SessionResumeTokenRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x1426dd9e0
struct BNetResponseData;

struct BNetResultPtr {
    void* ptr;
    void* pad;
    BNetResultPtr(const BNetResultPtr& other);
    ~BNetResultPtr();
};

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
}

struct BNetParsed {
    void* ptr;
    uint8_t pad08[72];
    ~BNetParsed() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct BNetJsonVal {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal() : f0(0), f8(0) {}
    BNetParsed bnet_JsonSubString_str_40_1() throw(...);
};

struct BNetResponseData {
    uint8_t pad0[96];
    uint64_t statusCode;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    BNetResultPtr HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo_FixedString_40(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal* outVal);
void bnet_Callback_SetData_FixedString_40(BNetResponseData* dst, const BNetParsed& src) throw(...);
void bnet_impl_UniquePtrFactory_StaticCast_FixedString_40(BNetResultPtr* out, BNetResponseData** src) throw(...);
}

inline BNetResultPtr::BNetResultPtr(const BNetResultPtr& other) {
    bnet_impl_UniquePtrFactory_StaticCast_FixedString_40(this, (BNetResponseData**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_FixedString_40(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    bnet_Callback_SetData_FixedString_40(this->result, val.bnet_JsonSubString_str_40_1());
    return *reinterpret_cast<BNetResultPtr*>(&this->result);
}
