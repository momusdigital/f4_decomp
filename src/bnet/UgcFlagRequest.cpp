// Functions of bnet/UgcFlagRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>
#include "shared/Input.h"

// @f4 0x14262e010
namespace ns_bnet_UgcFlagRequest_ctor {
extern unsigned char str_message[];
extern unsigned char str_application_json[];
extern unsigned char str_content_id[];
extern unsigned char str_ugc_comment_flag[];
extern unsigned char bnet_UgcFlagRequest_vftable[];
extern unsigned char str_abuse_type[];
extern unsigned char str_comment_id[];
void bnet_impl_JsonBuilder_AddKeyValue_char(__int64, __int64, __int64);
void bnet_HttpRequest_ctor_bnet_std(__int64, int, __int64, __int64, int, __int64, unsigned char);
void bnet_impl_JsonBuilder_AddKeyValue_int(__int64, __int64, int);
void bnet_impl_JsonBuilder_ObjectBegin(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken_User_bool(__int64, __int64, unsigned char);

struct M0_bnet_HttpRequest_dtor_bnet_std { __int64 d[1]; M0_bnet_HttpRequest_dtor_bnet_std(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor_bnet_std((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_HttpRequest_dtor_bnet_std(); };
struct LocalC {
    M0_bnet_HttpRequest_dtor_bnet_std m0;
    LocalC(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7);
};
LocalC::LocalC(__int64 value, __int64 arg2, __int64 value2, __int64 value3, __int64 value4, int value5, __int64 arg7)
    : m0(6, arg2, (__int64)str_ugc_comment_flag, 1, arg7, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_UgcFlagRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken_User_bool(self, value, 1);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)str_application_json);
    __int64 value6 = self + 136664;
    bnet_impl_JsonBuilder_ObjectBegin(value6);
    bnet_impl_JsonBuilder_AddKeyValue_char(value6, (__int64)str_content_id, value2);
    bnet_impl_JsonBuilder_AddKeyValue_char(value6, (__int64)str_comment_id, value3);
    bnet_impl_JsonBuilder_AddKeyValue_char(value6, (__int64)str_message, value4);
    bnet_impl_JsonBuilder_AddKeyValue_int(value6, (__int64)str_abuse_type, (unsigned int)value5);
    bnet_impl_JsonBuilder_ObjectEnd(value6);
}
}   // namespace ns_bnet_UgcFlagRequest_ctor

// @f4 0x14262e120
namespace ns_bnet_UgcFlagRequest_ctor_2 {
extern void* bnet_UgcFlagRequest_vftable[];

namespace bnet {

struct JsonWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* key, const void* value);
    void bnet_impl_JsonBuilder_AddKeyValue_int(const char* key, int value);
    void bnet_impl_JsonBuilder_ObjectEnd();
};

namespace bnet_HttpRequest_ctor_bnet_std {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void* auth, bool b);
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    char pad[0x215d8];
    JsonWriter json;
};

}

struct UgcFlagRequest : bnet_HttpRequest_ctor_bnet_std::Request {
    UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra);
};

// src: RTTI
UgcFlagRequest::UgcFlagRequest(const void* auth, const void* host, const void* contentId, const void* message, int abuseType, const void* extra)
    : Request(6, host, "/ugc-content/flag", 1, extra, false)
{
    *reinterpret_cast<void***>(this) = bnet_UgcFlagRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(auth, true);
    bnet_BaseHttpRequest_AddContentType("application/json");
    json.bnet_impl_JsonBuilder_ObjectBegin();
    json.bnet_impl_JsonBuilder_AddKeyValue_char("content_id", contentId);
    json.bnet_impl_JsonBuilder_AddKeyValue_char("message", message);
    json.bnet_impl_JsonBuilder_AddKeyValue_int("abuse_type", abuseType);
    json.bnet_impl_JsonBuilder_ObjectEnd();
}

}
}   // namespace ns_bnet_UgcFlagRequest_ctor_2

// @f4 0x14262e230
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

// @f4 0x14262e310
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
void* bnet_UgcFlagRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
