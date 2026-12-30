// Functions of bnet/UgcRateRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "shared/Input.h"

// @f4 0x14263e080
extern const char* bnet_UgcRateRequest_ENDPOINT;

struct RequestBase {
    void bnet_HttpRequest_ctor_bnet_std(int kind, void* session, const char* host, int secure, void* options, bool flag);
};

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddFingerprint(void* request);
void bnet_BaseHttpRequest_AddUserToken_User_bool(void* request, const char* url, bool value);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void bnet_impl_JsonBuilder_ObjectBegin(void* writer);
void bnet_impl_JsonBuilder_AddKeyValue_char(void* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_AddKeyValue_int(void* writer, const char* key, int value);
void bnet_impl_JsonBuilder_ObjectEnd(void* writer);

namespace bnet {

class __declspec(novtable) Request {
public:
    Request(int kind, void* session, const char* host, int secure, void* options, bool flag)
    {
        reinterpret_cast<RequestBase*>(this)->bnet_HttpRequest_ctor_bnet_std(kind, session, host, secure, options, flag);
    }
    virtual ~Request();
    char pad[0x215d0];
    char writer[0x10];
};

class UgcRateRequest : public Request {
public:
    UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options);
    virtual ~UgcRateRequest();
};

// src: reasoned name (bnet UgcRateRequest vtable store)
UgcRateRequest::UgcRateRequest(const char* url, void* session, const char* contentId, int rating, void* options)
    : Request(6, session, bnet_UgcRateRequest_ENDPOINT, 1, options, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, url, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_impl_JsonBuilder_ObjectBegin(writer);
    bnet_impl_JsonBuilder_AddKeyValue_char(writer, "content_id", contentId);
    bnet_impl_JsonBuilder_AddKeyValue_int(writer, "rating", rating);
    bnet_impl_JsonBuilder_ObjectEnd(writer);
}

}

// @f4 0x14263e170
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

// @f4 0x14263e250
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
void* bnet_UgcRateRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
