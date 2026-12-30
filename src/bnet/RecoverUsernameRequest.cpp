// Functions of bnet/RecoverUsernameRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14265eb00
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet_HttpRequest_ctor_bnet_std {

struct JsonWriter {
    uint8_t ucPad00[0x08];
};

class HttpRequestBase {
public:
    uint8_t ucPad08[0x215d0];
    JsonWriter kWriter;

    HttpRequestBase(
        uint32_t auiMethod,
        const char* apHost,
        const char* apPath,
        uint32_t auiFlag1,
        const char* apToken,
        bool abFlag2);
    virtual ~HttpRequestBase();
};

}  // namespace bnet_HttpRequest_ctor_bnet_std

void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet_HttpRequest_ctor_bnet_std::HttpRequestBase* apThis);
void bnet_BaseHttpRequest_AddContentType(bnet_HttpRequest_ctor_bnet_std::HttpRequestBase* apThis, const char* apContentType);
void bnet_impl_JsonBuilder_ObjectBegin(bnet_HttpRequest_ctor_bnet_std::JsonWriter* apWriter);
void bnet_impl_JsonBuilder_AddKeyValue_char(bnet_HttpRequest_ctor_bnet_std::JsonWriter* apWriter, const char* apKey, const char* apValue);
void bnet_impl_JsonBuilder_ObjectEnd(bnet_HttpRequest_ctor_bnet_std::JsonWriter* apWriter);

namespace bnet {

// src: RTTI ??_7RecoverPasswordRequest@bnet@@6B@
class RecoverUsernameRequest : public bnet_HttpRequest_ctor_bnet_std::HttpRequestBase {
public:
    RecoverUsernameRequest(const char* apHost, const char* apUsername, const char* apToken);
    virtual ~RecoverUsernameRequest();
};

RecoverUsernameRequest::RecoverUsernameRequest(
    const char* apHost,
    const char* apUsername,
    const char* apToken)
    : HttpRequestBase(1, apHost, "/accounts/recover/username", 1, apToken, false) {
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_impl_JsonBuilder_ObjectBegin(&kWriter);
    bnet_impl_JsonBuilder_AddKeyValue_char(&kWriter, "email_address", apUsername);
    bnet_impl_JsonBuilder_ObjectEnd(&kWriter);
}

}  // namespace bnet

// @f4 0x14265ec10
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

// @f4 0x14265ee30
// src: RTTI (bnet::RecoverPasswordRequest, virtual function slot 3)

struct bnet_RecoverPasswordResult {
    void* object;
    void* owner;
};

struct bnet_RecoverPasswordSource {
    uint8_t unknown00[4];
    uint32_t field04;
};

struct bnet_RecoverPasswordResponse {
    uint8_t unknown00[0x18];
    uint64_t handle;
};

class bnet_RecoverPasswordRequest {
public:
    virtual void dummy0();
    virtual void dummy1();
    virtual void dummy2();
    virtual void dummy3();
    virtual void SendResult(bnet_RecoverPasswordResult* result, uint64_t handle);

    uint8_t unknown00[0x22648 - 8];
    bnet_RecoverPasswordResponse* response;
    bnet_RecoverPasswordResponse* owner;
};

void bnet_HttpRequest_SetResponseInfo_bnet_std(bnet_RecoverPasswordRequest* self, bnet_RecoverPasswordSource* source,
                   bnet_RecoverPasswordSource* source2, void* context, int flags);
uint32_t bnet_HttpResponse_GetCode(bnet_RecoverPasswordSource* source);
uint64_t bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
bool bnet_HttpResponse_HasError(bnet_RecoverPasswordSource* source);

bnet_RecoverPasswordResult* bnet_RecoverUsernameRequest_ApplyResponse(bnet_RecoverPasswordRequest* self,
                                          bnet_RecoverPasswordResult* result,
                                          bnet_RecoverPasswordSource* source,
                                          void* context)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(self, source, source, context, 0);

    uint32_t id = source->field04;
    uint32_t value = bnet_HttpResponse_GetCode(source);
    uint64_t handle = bnet_StatusCodeToUslError(id, value);

    if (bnet_HttpResponse_HasError(source)) {
        self->SendResult(result, handle);
    } else {
        self->response->handle = handle;
        result->object = self->response;
        result->owner = self->owner;
        self->response = 0;
        self->owner = 0;
    }

    return result;
}
