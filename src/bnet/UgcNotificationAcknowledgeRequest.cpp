// Functions of bnet/UgcNotificationAcknowledgeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include "shared/Input.h"

// @f4 0x14263db70
extern void* bnet_UgcNotificationAcknowledgeRequest_ENDPOINT;
extern "C" void* bnet_UgcNotificationAcknowledgeRequest_vftable[];

extern void bnet_HttpRequest_ctor_bnet_std(void* self, int type, void* arg3, void* global, int count, uint64_t value, bool flag);
extern void bnet_BaseHttpRequest_AddBNETKey(void* self);
extern void bnet_BaseHttpRequest_AddFingerprint(void* self);
extern void bnet_BaseHttpRequest_AddUserToken_User_bool(void* self, void* target, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void* self, const char* contentType);
extern void bnet_impl_JsonBuilder_ObjectBegin(void* builder);
extern void bnet_impl_JsonBuilder_AddKeyValue_char(void* builder, const char* key, void* value);
extern void bnet_impl_JsonBuilder_ObjectEnd(void* builder);

namespace bnet
{

class UgcRequestBase
{
public:
    UgcRequestBase(int type, void* arg3, void* global, int count, uint64_t value, bool flag)
    {
        bnet_HttpRequest_ctor_bnet_std(this, type, arg3, global, count, value, flag);
    }
    ~UgcRequestBase();

    void* m_vtable;
    uint8_t m_baseData[0x215d0];
    uint64_t m_params;
};

class UgcNotificationAcknowledgeRequest : public UgcRequestBase
{
public:
    // src: RTTI 0x14263db70
    UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value);
};

UgcNotificationAcknowledgeRequest::UgcNotificationAcknowledgeRequest(void* target, void* arg3, void* contentId, uint64_t value)
    : UgcRequestBase(6, arg3, bnet_UgcNotificationAcknowledgeRequest_ENDPOINT, 1, value, false)
{
    m_vtable = bnet_UgcNotificationAcknowledgeRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, target, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_impl_JsonBuilder_ObjectBegin(&m_params);
    bnet_impl_JsonBuilder_AddKeyValue_char(&m_params, "content_id", contentId);
    bnet_impl_JsonBuilder_ObjectEnd(&m_params);
}

}

// @f4 0x14263dc40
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

// @f4 0x14263dd20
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
void* bnet_UgcNotificationAcknowledgeRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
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
