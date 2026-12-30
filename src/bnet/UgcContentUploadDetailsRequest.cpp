// Functions of bnet/UgcContentUploadDetailsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x14262a5c0
namespace ns_bnet_UgcContentUploadDetailsRequest_ctor {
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
namespace bnet { _impl::UgcPath bnet_UgcContentUploadDetailsRequest_GetQuery(unsigned long long); }

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcUploadDetails;
typedef UniquePtr<UgcUploadDetails> UgcUploadDetailsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcUploadDetailsCallbackValue,HttpResponseInfo> > UgcUploadDetailsRequestBase;
class UgcContentUploadDetailsRequest : public UgcUploadDetailsRequestBase {
public:
    UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase& callback);
};

// src: bnet::UgcContentUploadDetailsRequest RTTI and the bound HTTP base constructor.
UgcContentUploadDetailsRequest::UgcContentUploadDetailsRequest(const void* options, const void* service, unsigned long long uploadId, const CbBase& callback)
    : UgcUploadDetailsRequestBase(6, service, bnet_UgcContentUploadDetailsRequest_GetQuery(uploadId).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(options, true);
}
}
}   // namespace ns_bnet_UgcContentUploadDetailsRequest_ctor

// @f4 0x14262abf0
namespace ns_bnet_UgcContentUploadDetailsRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetPayload {
    uint8_t data[0x230];
};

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
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
void bnet_HttpRequest_SetResponseInfo_UgcUploadDetails(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
BNetPayload* bnet_UgcUploadDetails_ctor(BNetPayload* self);
__declspec(noalias) void bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails(BNetScopedData* self, void* ptr) throw(...);
void bnet_UgcConverter_ConvertUploadDetails(void* node, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_UgcUploadDetails(this, (BNetResponseData**)&other);
}

inline BNetScopedData::BNetScopedData(BNetPayload* p) {
    bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails(this, p);
}

static inline BNetPayload* AllocPayload() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetPayload));
    if (mem) {
        return bnet_UgcUploadDetails_ctor(static_cast<BNetPayload*>(mem));
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_UgcUploadDetails(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData holder(AllocPayload());
    BNetPayload* payload = holder.ptr;
    bnet_UgcConverter_ConvertUploadDetails(node, payload, &parseErr, &errBuf);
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
}   // namespace ns_bnet_UgcContentUploadDetailsRequest_ApplyResponse

// @f4 0x14262ae50
namespace ns_bnet_UgcContentUploadDetailsRequest_GetQuery {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
}

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// The length of a text.
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

// A number formatted as text: bnet::_impl::FixedString<128, 1, 1, StdAllocator<char>>.
class NumberText
{
public:
    NumberText() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    // Formats into the string (printf style).
    NumberText& bnet_impl_detail_FixedString_format_128_1(const char* format, ...);

    const char* c_str() const
    {
        return m_dynamicBuffer.limit - m_dynamicBuffer.first != 0 ? m_dynamicBuffer.first : m_buffer;
    }
    uint64_t length() const { return m_length; }

private:
    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[128];
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    explicit bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        bnet_impl_detail_FixedString_Append_char_1024(text);
    }
    ~bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor();

    void append(const char* prefix, const char* value, size_t count)
    {
        bnet_impl_detail_FixedString_Append_1024_uint64(prefix, bnet_impl_StringUtil_CodePointLength_char(prefix));
        bnet_impl_detail_FixedString_Append_1024_uint64(value, count);
    }

private:
    // Append text, and append a number of characters.
    void bnet_impl_detail_FixedString_Append_char_1024(const char* text);
    void bnet_impl_detail_FixedString_Append_1024_uint64(const char* text, uint64_t count);

    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[1024];
};
typedef bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor FixedString1024;

extern const char* bnet_UgcContentUploadDetailsRequest_ENDPOINT;

namespace bnet
{
class UgcContentUploadDetailsRequest
{
private:
    static FixedString1024 GetQuery(uint64_t uploadId);
};
}

// src: PDB 1.10.155 0x14262ae50
FixedString1024 bnet::UgcContentUploadDetailsRequest::GetQuery(uint64_t uploadId)
{
    FixedString1024 query(bnet_UgcContentUploadDetailsRequest_ENDPOINT);
    NumberText id;
    id.bnet_impl_detail_FixedString_format_128_1("%llu", uploadId);
    query.append("?upload_id=", id.c_str(), id.length());
    return query;
}
}   // namespace ns_bnet_UgcContentUploadDetailsRequest_GetQuery
