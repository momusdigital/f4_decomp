// Functions of bnet/UgcContentRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x142629a10
namespace ns_bnet_UgcContentRequest_ctor {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, unsigned N, bool Expand, bool Terminate, class Allocator>
class FixedString {
public:
    char* first;
    char* last;
    char* end;
    size_t length;
    C local[N];
    const char* Data() const { return end == first ? local : first; }
    ~FixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
}
typedef _detail::FixedString<char, 1024, true, true, StdAllocator<char> > UgcPath;
} }
namespace bnet { _impl::UgcPath bnet_UgcContentRequest_GetQuery(const char*); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcContent;
typedef UniquePtr<UgcContent> UgcContentCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddLanguage();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcContentCallbackValue,HttpResponseInfo> > UgcContentRequestBase;
class UgcContentRequest : public UgcContentRequestBase {
public:
    UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase& callback);
};

// src: bnet::UgcContentRequest RTTI and the bound HTTP base constructor.
UgcContentRequest::UgcContentRequest(const void* options, const void* service, const char* contentId, const CbBase& callback)
    : UgcContentRequestBase(6, service, bnet_UgcContentRequest_GetQuery(contentId).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(options, true);
    bnet_BaseHttpRequest_AddLanguage();
}
}
}   // namespace ns_bnet_UgcContentRequest_ctor

// @f4 0x142629dc0
namespace ns_bnet_UgcContentRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern "C" const char str_platform_response_content[];   // "platform.response.content"
extern "C" const char str_platform_response_content_not_found_in_J[];   // the not-found message

// The parsed content payload (0xbfe0 bytes) with its own constructor (0x142629670).
struct BNetPayload {
    BNetPayload();
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    uint8_t data[0xbfe0];
};
typedef BNetPayload BNetPayload;

struct BNetScopedData {
    BNetPayload* ptr;
    void (*deleter)(void*);

    BNetScopedData(BNetPayload* p);
    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData data;
    uint64_t statusCode;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo_UniquePtr_UgcContent(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_bnet_UgcContent(BNetScopedData* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertContent(void* node, bool flag, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcContent(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_bnet_UgcContent(this, p);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name (0x142629dc0: the content-key sibling of 0x14263d7c0)
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_UniquePtr_UgcContent(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), str_platform_response_content, &node) != 0) {
        this->LogError(str_platform_response_content_not_found_in_J);
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetScopedData holder(new (bnet_impl_Memory_s_allocator(sizeof(BNetPayload))) BNetPayload);
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetPayload* payload = holder.ptr;
    bnet_UgcConverter_ConvertContent(node, false, payload, &parseErr, &errBuf);
    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }

    this->result->statusCode = errCode;
    BNetResponseData* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetPayload* tmpPtr = res->data.ptr;
    res->data.ptr = payload;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_UgcContentRequest_ApplyResponse
