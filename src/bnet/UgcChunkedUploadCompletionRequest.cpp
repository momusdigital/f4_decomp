// Functions of bnet/UgcChunkedUploadCompletionRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>
#include "shared/Input.h"

// @f4 0x142697730
extern void* bnet_UgcChunkedUploadCompletionRequest_ENDPOINT;
extern void bnet_BaseHttpRequest_AddBNETKey(void* req);
extern void bnet_BaseHttpRequest_AddFingerprint(void* req);
extern void bnet_BaseHttpRequest_AddUserToken_InternalUser(void* req, void* url);
extern void bnet_BaseHttpRequest_AddContentType(void* req, const char* contentType);
extern void bnet_impl_JsonBuilder_ObjectBegin(void* json);
extern void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(void* json, const char* key, void* value);
extern void bnet_impl_JsonBuilder_AddKeyValue_char(void* json, const char* key, void* value);
extern void bnet_impl_JsonBuilder_ObjectEnd(void* json);

namespace bnet_HttpRequest_ctor_bnet_std {
struct HttpRequestBase {
    uint8_t data[0x215d0];
    HttpRequestBase(int method, void* arg2, void* host, int flag1, void* arg5, bool flag2);
    virtual ~HttpRequestBase();
};
} // namespace bnet_HttpRequest_ctor_bnet_std

namespace bnet {

class UgcChunkedUploadCompletionRequest : public bnet_HttpRequest_ctor_bnet_std::HttpRequestBase {
public:
    uint8_t jsonBuilder[0x10];

    // src: RTTI 0x142697730
    UgcChunkedUploadCompletionRequest(
        void* url,
        void* context,
        void* uploadId,
        void* checksum,
        void* callback);
    virtual ~UgcChunkedUploadCompletionRequest();
};

UgcChunkedUploadCompletionRequest::UgcChunkedUploadCompletionRequest(
    void* url,
    void* context,
    void* uploadId,
    void* checksum,
    void* callback)
    : HttpRequestBase(6, context, bnet_UgcChunkedUploadCompletionRequest_ENDPOINT, 1, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_InternalUser(this, url);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_impl_JsonBuilder_ObjectBegin(jsonBuilder);
    bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(jsonBuilder, "upload_id", uploadId);
    bnet_impl_JsonBuilder_AddKeyValue_char(jsonBuilder, "checksum", checksum);
    bnet_impl_JsonBuilder_ObjectEnd(jsonBuilder);
}

} // namespace bnet

// @f4 0x142697820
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

// @f4 0x142697900
struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo_bnet_std(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_UgcChunkedUploadCompletionRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(output, &owner->target);
    }
    return output;
}
