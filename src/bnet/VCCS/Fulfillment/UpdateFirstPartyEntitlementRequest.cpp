// Functions of bnet/VCCS/Fulfillment/UpdateFirstPartyEntitlementRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include <cstdint>

// @f4 0x14268a6c0
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor {
extern unsigned char str_application_json[];
extern unsigned char str_fulfillment_update_first_party_entitlem[];
extern unsigned char bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_vftable[];
extern unsigned char str_api_key[];
void bnet_impl_JsonBuilder_AddKeyValue_char(__int64, __int64, __int64);
void bnet_HttpRequest_ctor_bnet_std(__int64, int, __int64, __int64, int, __int64, unsigned char);
void bnet_impl_JsonBuilder_ObjectBegin(__int64);
void bnet_impl_JsonBuilder_ObjectEnd(__int64);
void bnet_BaseHttpRequest_AddBNETKey(__int64);
void bnet_BaseHttpRequest_AddContentType(__int64, __int64);
void bnet_BaseHttpRequest_AddFingerprint(__int64);
void bnet_BaseHttpRequest_AddUserToken_char(__int64, __int64, int);
void bnet_BaseHttpRequest_AddVCCSPlatform(__int64);

struct M0_bnet_HttpRequest_dtor_bnet_std { __int64 d[1]; M0_bnet_HttpRequest_dtor_bnet_std(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { bnet_HttpRequest_ctor_bnet_std((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_HttpRequest_dtor_bnet_std(); };
struct LocalC {
    M0_bnet_HttpRequest_dtor_bnet_std m0;
    LocalC(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5);
};
LocalC::LocalC(__int64 value, __int64 arg2, __int64 arg3, __int64 value2, __int64 arg5)
    : m0(10, arg2, (__int64)str_fulfillment_update_first_party_entitlem, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(self);
    bnet_BaseHttpRequest_AddFingerprint(self);
    bnet_BaseHttpRequest_AddUserToken_char(self, value, 0);
    bnet_BaseHttpRequest_AddVCCSPlatform(self);
    bnet_BaseHttpRequest_AddContentType(self, (__int64)str_application_json);
    bnet_impl_JsonBuilder_ObjectBegin(self + 136664);
    bnet_impl_JsonBuilder_AddKeyValue_char(self + 136664, (__int64)str_api_key, value2);
    bnet_impl_JsonBuilder_ObjectEnd(self + 136664);
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor

// @f4 0x14268a790
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo {
// bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo: constructor of UpdateFirstPartyEntitlementRequest (src: PDB RTTI)

extern "C" {
    void bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init(void*, void*, void*, unsigned int, void*, void*) throw(...);
    extern char bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_vftable[];
}

// Base ctor binds to the raw bnet_HttpRequest_ctor_bnet_std symbol via the namespace placeholder trick.
namespace bnet_HttpRequest_ctor_bnet_std {
struct Base {
    void* pad;
    Base(unsigned int, void*, char const*, unsigned int, void*, unsigned char) throw(...);
    ~Base();
};
}


struct UpdateFirstPartyEntitlementRequest : bnet_HttpRequest_ctor_bnet_std::Base
{
    void* vftable;
    void* m;

    UpdateFirstPartyEntitlementRequest(void*, void*, unsigned int, void*, void*, void*);
};

UpdateFirstPartyEntitlementRequest::UpdateFirstPartyEntitlementRequest(
    void* p1, void* p2, unsigned int p3, void* p4, void* p5, void* p6)
    : Base(10, p2, "/fulfillment/update_first_party_entitlements", 1, p6, 0)
{
    *(void**)this = bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_vftable;
    bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init(this, p2, p1, p3, p4, p5);
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor_ExternalAuthInfo

// @f4 0x14268a840
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_dtor {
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
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_dtor

// @f4 0x14268a920
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ApplyResponse {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, void*);
    uint8_t pad8[0x22640];
    unsigned char m22648; // +0x22648
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void*, Object3*);
void* bnet_HttpRequest_SetResponseInfo_bnet_std(void*, void*, void*, void*, int);
void* bnet_StatusCodeToVCCSError(int, int);
int bnet_HttpResponse_GetCode(void*);
unsigned char bnet_HttpResponse_HasError(void*);

void* bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ApplyResponse(Object2* apArg1, void* apArg2, Object* apArg3, void* apArg4)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(apArg1, apArg3, apArg3, apArg4, 0);
    int value2 = apArg3->m4;
    int result2 = bnet_HttpResponse_GetCode(apArg3);
    void* result3 = bnet_StatusCodeToVCCSError(value2, result2);
    unsigned char result4 = bnet_HttpResponse_HasError(apArg3);
    if (result4 != 0)
    {
        apArg1->vf4(apArg2, result3);
    }
    else
    {
        Object3* sub = (Object3*)&apArg1->m22648;
        sub->m0->m18 = 0;
        bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(apArg2, sub);
    }
    return apArg2;
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ApplyResponse

// @f4 0x14268a9c0
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init {
// src: symbol AddVCCSPlatform and the request writer's member offset.
class BaseHttpRequest
{
public:
    void AddVCCSPlatform();

private:
    std::aligned_storage<0x215d8, 8>::type requestState;
};

// src: symbol BeginObject.
class JsonWriter
{
public:
    void BeginObject();
};

struct AuthToken;

// src: JSON writer owned by the request.
struct EntitlementRequest : BaseHttpRequest
{
    void bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init(const void*, const char* endpoint, const void*,
                       const AuthToken* auth, const char* apiKey);
    JsonWriter json;
};

// src: the token uses allocated text when its range is nonempty.
struct AuthToken
{
    std::aligned_storage<0x10, 8>::type tokenState;
    const char* textBegin;
    const char* textCapacityEnd;
    const char* textEnd;
    const char* inlineCapacityEnd;
    char inlineText;

    const char* Text() const
    {
        const ptrdiff_t reservedLength = textEnd - textBegin;
        return reservedLength ? textBegin : &inlineText;
    }
};

extern "C" const char str_application_json[]; // src: string "application/json".
extern "C" const char str_api_key[]; // src: string "api_key".
extern "C" const char str_token[]; // src: string "token".
extern "C" void bnet_BaseHttpRequest_AddBNETKey(BaseHttpRequest* request);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* request);
extern "C" void bnet_BaseHttpRequest_AddUserToken_char(BaseHttpRequest* request, const char* endpoint, int flags);
extern "C" void bnet_BaseHttpRequest_AddContentType(BaseHttpRequest* request, const char* contentType);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* writer, const char* key, const char* value);
extern "C" void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* writer);

// src: address placeholder for request setup that writes the token and API key.
void EntitlementRequest::bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init(const void*, const char* endpoint,
                   const void*, const AuthToken* auth, const char* apiKey)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_char(this, endpoint, 0);
    AddVCCSPlatform();
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);

    while (!auth)
    {
        json.BeginObject();
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, str_api_key, apiKey);
        return bnet_impl_JsonBuilder_ObjectEnd(&json);
    }

    const char* token = auth->Text();
    json.BeginObject();
    bnet_impl_JsonBuilder_AddKeyValue_char(&json, str_token, token);
    bnet_impl_JsonBuilder_AddKeyValue_char(&json, str_api_key, apiKey);
    return bnet_impl_JsonBuilder_ObjectEnd(&json);
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_Init

// @f4 0x14268aab0
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char str_token[];
extern char str_api_key[];
void bnet_impl_JsonBuilder_ObjectBegin(void*);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*, void*, unsigned __int64);
void bnet_impl_JsonBuilder_ObjectEnd(void*);

void bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	bnet_impl_JsonBuilder_ObjectBegin(&apThis->k215d8);
	bnet_impl_JsonBuilder_AddKeyValue_char(&apThis->k215d8, str_token, auiArg1);
	bnet_impl_JsonBuilder_AddKeyValue_char(&apThis->k215d8, str_api_key, auiArg2);
	bnet_impl_JsonBuilder_ObjectEnd(&apThis->k215d8);
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody

// @f4 0x14268ab10
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody_2 {
struct Object;

struct Member215d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x215d8];
	Member215d8_Object k215d8;
};

extern char str_api_key[];
void bnet_impl_JsonBuilder_ObjectBegin(void*);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*, void*, unsigned __int64);
void bnet_impl_JsonBuilder_ObjectEnd(void*);

void bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody_2(Object* apThis, unsigned __int64 auiArg1)
{
	bnet_impl_JsonBuilder_ObjectBegin(&apThis->k215d8);
	bnet_impl_JsonBuilder_AddKeyValue_char(&apThis->k215d8, str_api_key, auiArg1);
	bnet_impl_JsonBuilder_ObjectEnd(&apThis->k215d8);
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_SetBody_2
