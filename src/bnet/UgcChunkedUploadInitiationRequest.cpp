// Functions of bnet/UgcChunkedUploadInitiationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdarg>
#include <type_traits>
#include <stdint.h>
#include <new>

// @f4 0x142697b10
namespace ns_bnet_UgcChunkedUploadInitiationRequest_ctor {
struct CbBase;
extern const char* bnet_UgcChunkedUploadInitiationRequest_ENDPOINT;
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
    void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(const char* name, unsigned long long value);
    void bnet_impl_JsonBuilder_ObjectEnd();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;

typedef unsigned long long ChunkInitiationResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_InternalUser(const void*);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<ChunkInitiationResult,HttpResponseInfo> > ChunkInitiationBase;
enum Platform : int;
const char* PlatformEnumToString(Platform);
struct OptionalPlatform {
    Platform value;
    bool present;
    OptionalPlatform(const OptionalPlatform&);
    ~OptionalPlatform() { if (present) present = false; }
};
class UgcChunkedUploadInitiationRequest : public ChunkInitiationBase {
public:
    UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ChunkInitiationBase)];
    RequestBodyWriter writer;
};
// src: request RTTI and the JSON keys used to initiate a chunked upload.
UgcChunkedUploadInitiationRequest::UgcChunkedUploadInitiationRequest(const void* options, const void* service, const char* contentId, OptionalPlatform platform, const char* filename, unsigned long long parts, const CbBase& callback)
    : ChunkInitiationBase(6, service, bnet_UgcChunkedUploadInitiationRequest_ENDPOINT, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_InternalUser(options);
    bnet_BaseHttpRequest_AddContentType("application/json");
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("content_id", contentId);
    writer.bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64("number_of_parts", parts);
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("filename", filename);
    if (platform.present)
        writer.bnet_impl_JsonBuilder_AddKeyValue_char("platform", PlatformEnumToString(platform.value));
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace ns_bnet_UgcChunkedUploadInitiationRequest_ctor

// @f4 0x142697ca0
namespace ns_bnet_UgcChunkedUploadInitiationRequest_dtor {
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
}   // namespace ns_bnet_UgcChunkedUploadInitiationRequest_dtor

// @f4 0x142697f00
namespace ns_bnet_UgcChunkedUploadInitiationRequest_ApplyResponse {
namespace bnet {

struct HttpResponse {
    uint32_t unk00;
    uint32_t statusCode;
};

struct UploadState {
    char pad00[0x10];
    bool started;
    char pad11[7];
    uint64_t uploadId;
    uint64_t result;
};

struct JsonValue;
struct ResultCode;

class UgcChunkedUploadInitiationRequest {
public:
    virtual void callback0();
    virtual void callback1();
    virtual void callback2();
    virtual void callback3();
    virtual void SetResult(ResultCode* result, uint64_t value);
    virtual void callback5();
    virtual void SetError(const char* message);

    ResultCode* ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra);

    char field_8[0x22640];
    UploadState* state;
};

} // namespace bnet

extern "C" void bnet_HttpRequest_SetResponseInfo_uint64(bnet::UgcChunkedUploadInitiationRequest* request, bnet::HttpResponse* response, bnet::HttpResponse* source, uint64_t context, int flags);
extern "C" int bnet_HttpResponse_GetCode(bnet::HttpResponse* response);
extern "C" uint64_t bnet_StatusCodeToUslError(uint32_t status, int code);
extern "C" char bnet_HttpResponse_HasError(bnet::HttpResponse* response);
extern "C" bnet::JsonValue* bnet_HttpResponse_GetData(bnet::HttpResponse* response);
extern "C" int bnet_ElementNode_GetNode(bnet::JsonValue* json, const char* name, bnet::JsonValue** out);
extern "C" int bnet_ElementNode_GetUnsignedLongLong(bnet::JsonValue* json, const char* name, uint64_t* out);
extern "C" void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(bnet::ResultCode* result, bnet::UploadState** slot);

extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];
extern const char str_upload_id[];
extern const char str_upload_id_not_found_in_Json[];

// src: PDB 1.10.155
bnet::ResultCode* bnet::UgcChunkedUploadInitiationRequest::ApplyResponse(ResultCode* result, HttpResponse* response, uint64_t extra)
{
    uint64_t context = extra;
    bnet_HttpRequest_SetResponseInfo_uint64(this, response, response, context, 0);
    uint32_t status = response->statusCode;
    uint64_t handle = bnet_StatusCodeToUslError(status, bnet_HttpResponse_GetCode(response));
    if (bnet_HttpResponse_HasError(response)) {
        SetResult(result, handle);
        return result;
    }
    JsonValue* platform;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(response), str_platform_response, &platform)) {
        SetError(str_platform_response_not_found_in_Json);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    uint64_t outValue;
    if (bnet_ElementNode_GetUnsignedLongLong(platform, str_upload_id, &outValue)) {
        SetError(str_upload_id_not_found_in_Json);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    UploadState** slot = &state;
    (*slot)->result = handle;
    UploadState* current = *slot;
    current->started = true;
    current->uploadId = outValue;
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_uint64(result, slot);
    return result;
}
}   // namespace ns_bnet_UgcChunkedUploadInitiationRequest_ApplyResponse
