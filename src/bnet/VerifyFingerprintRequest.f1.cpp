// Functions of bnet/VerifyFingerprintRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265ce60
namespace ns_bnet_VerifyFingerprintRequest_ctor {
struct CbBase;
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern "C" void* bnet_VerifyFingerprintRequest_ENDPOINT;
extern "C" uint8_t str_otp;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase& arg9);
};
}

extern "C++" {
struct DynFixedString
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* bnet_GlobalInfo_GetFingerprint(const void* arg);
DynFixedString bnet_AccountUtil_GenerateVerifyFingerprintUrl(void* global, const void* arg);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::VerifyFingerprintRequest* request, const char* type);
void bnet_BaseHttpRequest_AddUserToken_User(bnet::VerifyFingerprintRequest* request, void* arg);
void bnet_impl_JsonBuilder_ObjectBegin(uint8_t* data);
void bnet_impl_JsonBuilder_AddKeyValue_char(uint8_t* data, const uint8_t* source, void* arg);
void bnet_impl_JsonBuilder_ObjectEnd(uint8_t* data);

// src: PC_PDB_2019 0x14265ce60
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, void* arg5, const CbBase& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, bnet_AccountUtil_GenerateVerifyFingerprintUrl(bnet_VerifyFingerprintRequest_ENDPOINT, bnet_GlobalInfo_GetFingerprint(arg2)).GetText(), 1, arg9, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken_User(this, arg3);
    bnet_impl_JsonBuilder_ObjectBegin(payload);
    bnet_impl_JsonBuilder_AddKeyValue_char(payload, &str_otp, arg4);
    bnet_impl_JsonBuilder_AddKeyValue_char(payload, reinterpret_cast<const uint8_t*>("location"), arg5);
    bnet_impl_JsonBuilder_ObjectEnd(payload);
}
}   // namespace ns_bnet_VerifyFingerprintRequest_ctor

// @f4 0x14265cfc0
namespace ns_bnet_VerifyFingerprintRequest_ctor_2 {
struct CbBase;
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern "C" void* bnet_VerifyFingerprintRequest_ENDPOINT;
extern "C" uint8_t str_otp;

namespace bnet {
class HttpResponseInfo;
template <class R, class A> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int a, const void* b, const void* c, unsigned int d, const CbBase& e, bool f);
    virtual ~HttpRequest();
    uint8_t unk08[0x215d0];
    uint8_t payload[0x28];
};

class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo> > {
public:
    VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase& arg9);
};
}

extern "C++" {
struct DynFixedString
{
    char* begin;
    uint64_t unk08;
    char* end;
    uint64_t unk18;
    char inlineData[0xfb0];
    char* GetText() { char* t = begin; if (end == t) t = inlineData; return t; }
    ~DynFixedString()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            _mm_store_si128((__m128i*)&begin, _mm_setzero_si128());
            end = 0;
        }
    }
};
}

const void* bnet_GlobalInfo_GetFingerprint(const void* arg);
DynFixedString bnet_AccountUtil_GenerateVerifyFingerprintUrl(void* global, const void* arg);
void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::VerifyFingerprintRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::VerifyFingerprintRequest* request, const char* type);
void bnet_BaseHttpRequest_AddUserToken_User(bnet::VerifyFingerprintRequest* request, void* arg);
void bnet_impl_JsonBuilder_ObjectBegin(uint8_t* data);
void bnet_impl_JsonBuilder_AddKeyValue_char(uint8_t* data, const uint8_t* source, void* arg);
void bnet_impl_JsonBuilder_ObjectEnd(uint8_t* data);

// src: PC_PDB_2019 0x14265cfc0
bnet::VerifyFingerprintRequest::VerifyFingerprintRequest(const void* arg2, void* arg3, void* arg4, const CbBase& arg9)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, arg2, bnet_AccountUtil_GenerateVerifyFingerprintUrl(bnet_VerifyFingerprintRequest_ENDPOINT, bnet_GlobalInfo_GetFingerprint(arg2)).GetText(), 1, arg9, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken_User(this, arg3);
    bnet_impl_JsonBuilder_ObjectBegin(payload);
    bnet_impl_JsonBuilder_AddKeyValue_char(payload, &str_otp, arg4);
    bnet_impl_JsonBuilder_ObjectEnd(payload);
}
}   // namespace ns_bnet_VerifyFingerprintRequest_ctor_2
