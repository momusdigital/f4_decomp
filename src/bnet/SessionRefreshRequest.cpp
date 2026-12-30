// Functions of bnet/SessionRefreshRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdint>
#include <vector>
#include <string.h>
#include <new>
#include <cstdarg>
#include <stdint.h>

// @f4 0x1426b9a80
struct GlobalInfo;

struct JsonBuilder
{
    char m_json[4096];
    char m_editionStack[24];
};

struct _bnet_SessionTokenRequest_ctor
{
    const void* const* vftable;
    char gap_08[0x215d0];

    ~_bnet_SessionTokenRequest_ctor();
    _bnet_SessionTokenRequest_ctor(GlobalInfo* info, const char* url, void* callback);
};

struct SessionRefreshRequest : _bnet_SessionTokenRequest_ctor
{
    JsonBuilder m_builder;

    SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback);
};

extern const void* const bnet_SessionRefreshRequest_vftable[];
extern const char str_refresh_session[];
extern const char str_session_token[];
extern const char str_client_id[];

void bnet_impl_JsonBuilder_ObjectBegin(JsonBuilder* builder);
void bnet_impl_JsonBuilder_AddKeyValue_char(JsonBuilder* builder, const char* key, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(JsonBuilder* builder);

// src: RTTI
SessionRefreshRequest::SessionRefreshRequest(char* token, GlobalInfo& info, char* clientId, void* unused, void* callback)
    : _bnet_SessionTokenRequest_ctor(&info, str_refresh_session, callback)
{
    vftable = bnet_SessionRefreshRequest_vftable;
    bnet_impl_JsonBuilder_ObjectBegin(&m_builder);
    bnet_impl_JsonBuilder_AddKeyValue_char(&m_builder, str_session_token, token);

    if (clientId != 0 && *clientId != 0)
        bnet_impl_JsonBuilder_AddKeyValue_char(&m_builder, str_client_id, clientId);

    bnet_impl_JsonBuilder_ObjectEnd(&m_builder);
}

// @f4 0x1426b9ba0
struct Member_1426b9ba0 {
    ~Member_1426b9ba0();   // 0x14260c2a0
};

struct Base_1426b9ba0 {
    virtual ~Base_1426b9ba0();   // 0x14260c030
};

struct HttpRequest_1426b9ba0 : public Base_1426b9ba0 {
    char unk08[0x215d0];
    Member_1426b9ba0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_1426b9ba0();
};

// src: PDB 1.10.155
HttpRequest_1426b9ba0::~HttpRequest_1426b9ba0() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
