// Functions of bnet/AccountUnlinkingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/CbBase.h"

// @f4 0x1426c4a60
// Base service URL the unlink-account path is built on.
extern const char* bnet_ENDPOINT_14;
// vftable of bnet::AccountUnlinkingRequest.
extern const unsigned char bnet_AccountUnlinkingRequest_vftable[];
// Releases a string's heap buffer.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_application_json[];  // "application/json"

struct GlobalInfo;

enum AuthScheme
{
};

enum Platform
{
};

// Dynamic buffer of a bnet fixed string: three pointers, released through the allocator hook.
struct CharBuffer
{
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;

    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }
};

// bnet fixed string with 4000 characters of inline storage.
struct FixedString4000
{
    CharBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    char* c_str() { return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin; }
};

struct Url
{
    FixedString4000 m_url;
    bool m_queryStarted;
    char m_querySeparator;

    char* c_str() { return m_url.c_str(); }
};

// bnet::AccountUtil::GenerateUnlinkAccountUrl  // src: PDB 1.10.155
Url bnet_AccountUtil_GenerateUnlinkAccountUrl(const char* baseUrl, AuthScheme& scheme);


namespace bnet_std
{
struct void_t;
}

namespace bnet
{
class HttpResponseInfo;

template <class TResult, class TInfo>
class Callback;

// bnet::HttpRequest<bnet::Callback<bnet_std::void_t,bnet::HttpResponseInfo>>  // src: PDB 1.10.155
template <class TCallback>
class HttpRequest
{
public:
    HttpRequest(unsigned int auiServer, const void* apInfo, const void* apUrl, unsigned int auiMethod, const CbBase& arCallback,
                bool abFlag);
    ~HttpRequest();

    const unsigned char* m_vptr;
};
}  // namespace bnet
// bnet::BaseHttpRequest members.  // src: PDB 1.10.155
void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
void bnet_BaseHttpRequest_AddContentType(void* self, const char* contentType);
void bnet_BaseHttpRequest_AddFingerprint(void* self);
void bnet_BaseHttpRequest_AddPlatform(void* self);
void bnet_BaseHttpRequest_AddUserToken_char(void* self, const char* token, bool flag);

namespace bnet
{
class AccountUnlinkingRequest : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
{
public:
    AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform, const CbBase& callback);
};
}  // namespace bnet

// src: PDB 1.10.155 (bnet::AccountUnlinkingRequest::AccountUnlinkingRequest; vftable and RTTI in the symbol map)
// Builds the unlink-account request: the URL from the base service URL, then a JSON body, the token and the headers.
bnet::AccountUnlinkingRequest::AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform,
                                                       const CbBase& callback)
    : HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >(1, &info, bnet_AccountUtil_GenerateUnlinkAccountUrl(bnet_ENDPOINT_14, scheme).c_str(), 3, callback, false)
{
    m_vptr = bnet_AccountUnlinkingRequest_vftable;
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
    bnet_BaseHttpRequest_AddUserToken_char(this, token, true);
    bnet_BaseHttpRequest_AddPlatform(this);
}
