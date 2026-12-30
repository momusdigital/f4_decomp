// Functions of bnet/UgcAddVideoRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include "shared/Input.h"

// @f4 0x142628ef0
struct Headers { char pad[1]; };

namespace bnet {
struct UgcRequestBase_bnet_HttpRequest_ctor_bnet_std {
    UgcRequestBase_bnet_HttpRequest_ctor_bnet_std(int kind, void* p, const char* path, int flag, void* extra, bool b);
    virtual void v0();
    virtual ~UgcRequestBase_bnet_HttpRequest_ctor_bnet_std();
    char pad[0x215d8 - 8];
    Headers headers;
};

void bnet_BaseHttpRequest_AddBNETKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddUserToken_User_bool(void* r, void* url, bool b);
void bnet_BaseHttpRequest_AddContentType(void* r, const char* ct);
void bnet_impl_JsonBuilder_ObjectBegin(Headers* h);
void bnet_impl_JsonBuilder_AddKeyValue_char(Headers* h, const char* name, void* value);
void bnet_impl_JsonBuilder_ObjectEnd(Headers* h);

// src: RTTI
struct UgcAddVideoRequest : UgcRequestBase_bnet_HttpRequest_ctor_bnet_std {
    UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra);
    virtual ~UgcAddVideoRequest();
};

UgcAddVideoRequest::UgcAddVideoRequest(void* url, void* p, void* contentId, void* videoUrl, void* extra)
    : UgcRequestBase_bnet_HttpRequest_ctor_bnet_std(6, p, "/ugc-content/media/add-video", 1, extra, true)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, url, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_impl_JsonBuilder_ObjectBegin(&headers);
    bnet_impl_JsonBuilder_AddKeyValue_char(&headers, "content_id", contentId);
    bnet_impl_JsonBuilder_AddKeyValue_char(&headers, "video_url", videoUrl);
    bnet_impl_JsonBuilder_ObjectEnd(&headers);
}
}

// @f4 0x142628fe0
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

// @f4 0x1426290c0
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
void* bnet_UgcAddVideoRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
