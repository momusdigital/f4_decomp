// Functions of bnet/VerifyLinkRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d340
extern "C" {
    extern const void* bnet_ENDPOINT_6;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
    void bnet_BaseHttpRequest_AddFingerprint(void* self);
}

void bnet_BaseHttpRequest_AddUserToken_User(void* self, const void*);

struct _bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor {
    _bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor(uint32_t, const void*, const void*, uint32_t, const void*, bool);
    virtual ~_bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor();
    uint8_t pad[0x22660];
};

namespace bnet {

class VerifyLinkRequest : public _bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor {
public:
    VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5);
    virtual ~VerifyLinkRequest();

    uint32_t field22668;
};

// src: RTTI 0x14265d340
VerifyLinkRequest::VerifyLinkRequest(const void* arg2, const void* arg3, const uint32_t& arg4, const void* arg5)
    : _bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor(1, arg2, bnet_ENDPOINT_6, 0, arg5, false)
    , field22668(arg4)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User(this, arg3);
}

} // namespace bnet

// @f4 0x14265d3e0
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

// @f4 0x14265d730
// The singleton returned for the alternate object type.  src: reasoned name
extern "C" char str_Possible_causes_Invalid_or_missing_X_Cli_3[];

extern "C" char* bnet_BaseHttpRequest_GetAdditionalInfo(void* self, uint32_t type);

// Host object holding the secondary data block.  src: reasoned name
struct Host {
    char pad00[0x22648];
    char* data;          // +0x22648
};

// Picks the object row for a requested type.  src: reasoned name
char* bnet_VerifyLinkRequest_GetAdditionalInfo(Host* self, uint32_t type)
{
    if (type == 0x191)
        return str_Possible_causes_Invalid_or_missing_X_Cli_3;

    char* data = self->data;
    if (data != NULL)
        return data + 0x248;

    return bnet_BaseHttpRequest_GetAdditionalInfo(self, type);
}
