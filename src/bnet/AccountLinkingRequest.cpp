// Functions of bnet/AccountLinkingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142650640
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

// @f4 0x142650e60
const char* bnet_BaseHttpRequest_GetAdditionalInfo(void* a, int b, int c);

extern const char str_Possible_causes_Empty_or_malformed_JSON[];
extern const char str_Possible_causes_Invalid_or_missing_X_Cli[];
extern const char str_Possible_causes_External_authentication[];
extern const char str_Possible_causes_Error_verifying_external[];

struct SubData
{
    uint8_t body[0x258];
};

struct DataOwner
{
    uint8_t pad0[0x22648];
    SubData* sub;
};

const char* bnet_AccountLinkingRequest_GetAdditionalInfo(DataOwner* self, int a, int b, int c)
{
    bool is19c = false;
    switch (a)
    {
    case 0x190:
        return str_Possible_causes_Empty_or_malformed_JSON;
    case 0x191:
        return str_Possible_causes_Invalid_or_missing_X_Cli;
    case 0x199:
        return str_Possible_causes_External_authentication;
    case 0x19c:
        is19c = true;
        break;
    }
    if (is19c)
        return str_Possible_causes_Error_verifying_external;
    if (self->sub != 0)
        return (const char*)(self->sub->body + 0x258);
    return bnet_BaseHttpRequest_GetAdditionalInfo(self, a, b);
}

// @f4 0x142650f90
struct Writer
{
    void bnet_impl_JsonBuilder_ObjectBegin() throw();
    void bnet_impl_JsonBuilder_ObjectBegin_char(const char* name) throw();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, void* value) throw();
    void bnet_impl_JsonBuilder_ObjectEnd() throw();
};

struct Owner
{
    char pad[0x215d8];
    Writer writer;    // 0x215d8

    void bnet_AccountLinkingRequest_SetBody(void* token);
};

void Owner::bnet_AccountLinkingRequest_SetBody(void* token)
{
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_ObjectBegin_char("payload");
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("token", token);
    writer.bnet_impl_JsonBuilder_ObjectEnd();
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
