// Functions of bnet/AccountDeletionRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655b60
extern void* bnet_AccountDeletionRequest_vftable[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char* bnet_ENDPOINT_2;

namespace bnet {

struct PathBuffer {
    char* begin;
    char* end;
    char* capacity;
    char pad[8];
    char inlineData[0xfb0];
    const char* c_str() const { return capacity == begin ? inlineData : begin; }
    ~PathBuffer()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

const void* bnet_User_GetId(const void* account);
PathBuffer bnet_AccountUtil_GenerateDeletionUrl(const char* format, const void* arg);

namespace bnet_HttpRequest_ctor_bnet_std {

struct Request {
    Request(int method, const void* host, const char* path, int flags, const void* extra, bool b);
    ~Request();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    void bnet_BaseHttpRequest_AddUserToken_User(const void* account);
};

}

struct AccountDeletionRequest : bnet_HttpRequest_ctor_bnet_std::Request {
    AccountDeletionRequest(const void* host, const void* account, const void* extra);
};

// src: RTTI
AccountDeletionRequest::AccountDeletionRequest(const void* host, const void* account, const void* extra)
    : Request(1, host, bnet_AccountUtil_GenerateDeletionUrl(bnet_ENDPOINT_2, bnet_User_GetId(account)).c_str(), 3, extra, false)
{
    *reinterpret_cast<void***>(this) = bnet_AccountDeletionRequest_vftable;
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken_User(account);
}

}
