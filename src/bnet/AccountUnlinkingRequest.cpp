// Functions of bnet/AccountUnlinkingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426c4b70
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x1426c4c50
namespace bnet
{
struct HttpResponse;
struct ErrorInfo;

struct RequestResultData {
    char unknown00[0x18];
    ErrorInfo* error;
};

struct RequestResult;
void bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(RequestResult* out, const RequestResult* source);

struct RequestResult {
    RequestResultData* data;

    RequestResult(const RequestResult& other) { bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(this, &other); }
};

struct AccountUnlinkingRequest;

void bnet_HttpRequest_SetResponseInfo_bnet_std(AccountUnlinkingRequest* request, HttpResponse* response, HttpResponse* responseAgain, void* extra, int flags);
int bnet_HttpResponse_GetCode(HttpResponse* response);
ErrorInfo* StatusCodeToUslError(int status, int code);
bool bnet_HttpResponse_HasError(HttpResponse* response);

struct AccountUnlinkingRequest {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RequestResult HandleSuccess(ErrorInfo* error);

    RequestResult OnResponse(HttpResponse* response, void* extra);

    char unknown08[0x22640];
    RequestResult result;
};

struct HttpResponse {
    uint32_t unknown00;
    int status;
};

// src: RTTI bnet::AccountUnlinkingRequest (vtable slot 3), reasoned name: handles the HTTP response
RequestResult AccountUnlinkingRequest::OnResponse(HttpResponse* response, void* extra)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(this, response, response, extra, 0);
    int status = response->status;
    int code = bnet_HttpResponse_GetCode(response);
    ErrorInfo* error = StatusCodeToUslError(status, code);
    if (bnet_HttpResponse_HasError(response))
        return HandleSuccess(error);
    result.data->error = error;
    return result;
}
}

// @f4 0x1426c4cf0
struct Object_6c4cf0;
struct Object2_6c4cf0;

struct Object_6c4cf0
{
    uint8_t pad0[0x22648];
    Object2_6c4cf0* m22648;
};

struct Object2_6c4cf0
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

const char* bnet_BaseHttpRequest_GetAdditionalInfo(Object_6c4cf0*, int, void*);

const void* bnet_AccountUnlinkingRequest_GetAdditionalInfo(Object_6c4cf0* apArg1, int apArg2, void* apArg3)
{
    bool is194 = false;
    switch (apArg2)
    {
    case 0x191:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 0x194:
        is194 = true;
        break;
    }
    if (is194)
    {
        return "Possible causes:\012    - External Authentication scheme not linked\012";
    }
    if (apArg1->m22648 != 0)
    {
        return &apArg1->m22648->m248;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
