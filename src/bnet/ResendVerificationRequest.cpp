// Functions of bnet/ResendVerificationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x14265efc0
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

// @f4 0x14265f0a0
uint64_t bnet_StatusCodeToUslError(uint32_t, uint32_t);
uint32_t bnet_HttpResponse_GetCode(int64_t);
uint64_t bnet_HttpResponse_GetData(int64_t);
char bnet_HttpResponse_HasError(int64_t);
int bnet_ElementNode_GetBool(uint64_t, const char *, bool *);

struct Result_bnet_ResendVerificationRequest_ApplyResponse {
    int64_t data;
    int64_t extra;

    Result_bnet_ResendVerificationRequest_ApplyResponse(Result_bnet_ResendVerificationRequest_ApplyResponse &other)
    {
        data = other.data;
        extra = other.extra;
        other.data = 0;
        other.extra = 0;
    }
};

class Handler_bnet_ResendVerificationRequest_ApplyResponse {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual Result_bnet_ResendVerificationRequest_ApplyResponse Finish(uint64_t code);
    virtual void Unk_05();
    virtual void ReportError(const char *message);

    uint8_t bnet_HttpRequest_SetResponseInfo_bnet_std(int64_t, int64_t, uint64_t, uint32_t);
    Result_bnet_ResendVerificationRequest_ApplyResponse bnet_ResendVerificationRequest_ApplyResponse(int64_t a3, uint64_t a4);
};

Result_bnet_ResendVerificationRequest_ApplyResponse Handler_bnet_ResendVerificationRequest_ApplyResponse::bnet_ResendVerificationRequest_ApplyResponse(int64_t a3, uint64_t a4)
{
    uint32_t v1;
    uint32_t code2;
    uint64_t statusCodeToUslError;
    bool resent;

    bnet_HttpRequest_SetResponseInfo_bnet_std(a3,a3,a4,0);
    v1 = *(uint32_t *)(a3 + 4);
    code2 = bnet_HttpResponse_GetCode(a3);
    statusCodeToUslError = bnet_StatusCodeToUslError(v1,code2);
    if (bnet_HttpResponse_HasError(a3) != '\0') {
        return Finish(statusCodeToUslError);
    }
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(a3),"resent",&resent) != 0) {
        ReportError("\"resent\" not found in JSON");
        return Finish(0x2000000000005);
    }
    if (!resent) {
        return Finish(0x4000000000030);
    }
    Result_bnet_ResendVerificationRequest_ApplyResponse *pending = (Result_bnet_ResendVerificationRequest_ApplyResponse *)((uint8_t *)this + 0x22648);
    *(uint64_t *)(pending->data + 0x18) = statusCodeToUslError;
    return *pending;
}
