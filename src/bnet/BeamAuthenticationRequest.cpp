// Functions of bnet/BeamAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <algorithm>
#include <utility>

// @f4 0x1426c3100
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

// @f4 0x1426ddf30
namespace bnet {

struct HttpRequestBase_bnet_HttpRequest_ctor_BeamAuthResult
{
    HttpRequestBase_bnet_HttpRequest_ctor_BeamAuthResult(int kind, void* a, void* b, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_bnet_HttpRequest_ctor_BeamAuthResult();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddContentType(void* r, const char* ct);

// src: PC_PDB_2019 (vtable ??_7BeamAuthenticationRequest@bnet@@6B@)
struct BeamAuthenticationRequest : HttpRequestBase_bnet_HttpRequest_ctor_BeamAuthResult
{
    BeamAuthenticationRequest(void* a, void* b, void* extra);
    virtual void v0();
};

BeamAuthenticationRequest::BeamAuthenticationRequest(void* a, void* b, void* extra)
    : HttpRequestBase_bnet_HttpRequest_ctor_BeamAuthResult(1, a, b, 1, extra, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
}

}

// @f4 0x1426de4c0
extern uint8_t str_Possible_causes_Invalid_or_missing_X_Cli_4;
extern uint8_t str_Possible_causes_Empty_or_malformed_JSON_3;

struct GameData
{
    uint8_t pad00[0x22648];
    void* unk22648;
};

void* bnet_BaseHttpRequest_GetAdditionalInfo(void* gameData, int index, void* extra);

// bnet_BeamAuthenticationRequest_GetAdditionalInfo: 57 bytes. No name is bound to this address in the symbol map.
void* bnet_BeamAuthenticationRequest_GetAdditionalInfo(GameData* gameData, int index, void* extra)
{
    switch (index)
    {
    case 0x190:
        return &str_Possible_causes_Empty_or_malformed_JSON_3;
    case 0x191:
        if (index == index)
            return &str_Possible_causes_Invalid_or_missing_X_Cli_4;
        break;
    }
    void* result = gameData->unk22648;
    if (result != 0)
        return (char*)result + 0x258;
    return bnet_BaseHttpRequest_GetAdditionalInfo(gameData, index, extra);
}
