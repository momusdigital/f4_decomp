// Functions of bnet/Session/GameAccountGameCodeAuthRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>

// @f4 0x1426c8420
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

struct GameAccountGameCodeAuthRequest : _bnet_SessionTokenRequest_ctor
{
    JsonBuilder m_builder;

    GameAccountGameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback);
};

extern const void* const bnet_Session_GameAccountGameCodeAuthRequest_vftable[];

void bnet_impl_JsonBuilder_ObjectBegin(JsonBuilder* builder);
void bnet_impl_JsonBuilder_AddKeyValue_char(JsonBuilder* builder, const char* key, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(JsonBuilder* builder);

// src: RTTI
GameAccountGameCodeAuthRequest::GameAccountGameCodeAuthRequest(GlobalInfo& info, char* code, char* clientId, void* callback)
    : _bnet_SessionTokenRequest_ctor(&info, "/game-account/game-code-login", callback)
{
    vftable = bnet_Session_GameAccountGameCodeAuthRequest_vftable;
    bnet_impl_JsonBuilder_ObjectBegin(&m_builder);
    bnet_impl_JsonBuilder_AddKeyValue_char(&m_builder, "code", code);

    if (clientId != 0 && *clientId != 0)
        bnet_impl_JsonBuilder_AddKeyValue_char(&m_builder, "client_id", clientId);

    bnet_impl_JsonBuilder_ObjectEnd(&m_builder);
}

// @f4 0x1426c84d0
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
