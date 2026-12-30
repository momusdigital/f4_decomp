// Functions of bnet/AddFingerprintRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142655e30
extern const char str_application_json[];                 // "application/json"
extern unsigned __int64 bnet_ENDPOINT_3;
extern void (__cdecl *bnet_impl_detail_ToValue_ctor_helper)(void* pBuffer);

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

template <int N>
struct FixedString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];

    const char* c_str() const { return m_dynamicBuffer.m_pCapacityEnd == m_dynamicBuffer.m_pData ? m_buffer : m_dynamicBuffer.m_pData; }
};

struct Url
{
    ~Url()
    {
        if (m_url.m_dynamicBuffer.m_pData) {
            bnet_impl_detail_ToValue_ctor_helper(m_url.m_dynamicBuffer.m_pData);
            m_url.m_dynamicBuffer.m_pData = 0;
            m_url.m_dynamicBuffer.m_pEnd = 0;
            m_url.m_dynamicBuffer.m_pCapacityEnd = 0;
        }
    }

    FixedString<4000> m_url;
    bool m_queryStarted;
    char m_querySeparator;
};

extern "C" unsigned __int64 bnet_User_GetId(void* user);
Url bnet_AccountUtil_GenerateAddFingerprintUrl(const char* path, unsigned __int64 id);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
void bnet_BaseHttpRequest_AddContentType(void* self, const char* contentType);
void bnet_BaseHttpRequest_AddFingerprint(void* self);


struct bnet_HttpRequest_ctor_bnet_std_
{
    bnet_HttpRequest_ctor_bnet_std_(int kind, void* session, const char* url, int flags, void* callback, bool flag);
    virtual ~bnet_HttpRequest_ctor_bnet_std_();
};

struct AddFingerprintRequest : bnet_HttpRequest_ctor_bnet_std_
{
    // bnet::AddFingerprintRequest::AddFingerprintRequest  // src: PDB 1.10.155
    AddFingerprintRequest(void* arg2, void* user, void* callback);
    virtual ~AddFingerprintRequest();
};

AddFingerprintRequest::AddFingerprintRequest(void* arg2, void* user, void* callback)
    : bnet_HttpRequest_ctor_bnet_std_(1, arg2, bnet_AccountUtil_GenerateAddFingerprintUrl((const char*)bnet_ENDPOINT_3, bnet_User_GetId(user)).m_url.c_str(), 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
}
