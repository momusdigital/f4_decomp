// Functions of bnet/UsernameValidationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265cb70
extern "C" void(__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void* pBuffer);
extern "C" const char* bnet_ENDPOINT_5;
extern const void* const bnet_UsernameValidationRequest_vftable[];

namespace bnet {

struct DynamicBuffer
{
    char* m_pData;
    char* m_pEnd;
    char* m_pCapacityEnd;
};

struct UrlString
{
    DynamicBuffer m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[4000];

    ~UrlString()
    {
        if (m_dynamicBuffer.m_pData != nullptr) {
            bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer.m_pData);
            m_dynamicBuffer.m_pData = nullptr;
            m_dynamicBuffer.m_pEnd = nullptr;
            m_dynamicBuffer.m_pCapacityEnd = nullptr;
        }
    }
};

struct Url
{
    UrlString m_url;
    bool m_queryStarted;
    char m_querySeparator;

    const char* c_str() const
    {
        return m_url.m_dynamicBuffer.m_pCapacityEnd == m_url.m_dynamicBuffer.m_pData ? m_url.m_buffer
                                                                                     : m_url.m_dynamicBuffer.m_pData;
    }
};

Url bnet_AccountUtil_GenerateAuthUrl(const char* pServerUrl);

struct GlobalInfo;
struct HttpResponseInfo;
template <class T, class U>
struct Callback;

void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor(void* self, int server, const GlobalInfo& info, const char* pUrl, int method,
                   Callback<bool, HttpResponseInfo>& callback, bool deferred);
void bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor(void* self);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* self);
void bnet_BaseHttpRequest_AddFingerprint(void* self);

struct HttpRequestBase
{
    void* m_pVTable;

    HttpRequestBase(int server, const GlobalInfo& info, const char* pUrl, int method,
                    Callback<bool, HttpResponseInfo>& callback, bool deferred)
    {
        bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_ctor(this, server, info, pUrl, method, callback, deferred);
    }
    ~HttpRequestBase() { bnet_HttpRequest_bnet_Callback_bool_bnet_HttpResponseInfo_dtor(this); }
};

class UsernameValidationRequest : public HttpRequestBase
{
public:
    UsernameValidationRequest(const GlobalInfo& info, const char* pUsername, Callback<bool, HttpResponseInfo>& callback);
};

// src: PC_PDB_2019 0x14265cb70
UsernameValidationRequest::UsernameValidationRequest(const GlobalInfo& info, const char* pUsername,
                                                     Callback<bool, HttpResponseInfo>& callback)
    : HttpRequestBase(1, info, bnet_AccountUtil_GenerateAuthUrl(bnet_ENDPOINT_5).c_str(), 0, callback, false)
{
    m_pVTable = (void*)bnet_UsernameValidationRequest_vftable;
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}

}  // namespace bnet
