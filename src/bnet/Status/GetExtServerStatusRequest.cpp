// Functions of bnet/Status/GetExtServerStatusRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x1426957e0
namespace ns_bnet_Status_GetExtServerStatusRequest_ctor {
typedef void (*DeallocateFn)(void* pBlock);

extern DeallocateFn bnet_impl_detail_ToValue_ctor_helper;  // allocator's deallocate entry

struct CbBase;  // callback wrapper base the request constructor forwards to

// Heap block the text buffer uses when the inline characters do not fit.  // src: PDB 1.10.155
struct DynamicBuffer
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// Fixed-capacity text buffer with a large inline character array.
struct UrlText
{
    DynamicBuffer m_dynamicBuffer;             // +0x00
    __declspec(align(16)) char mBuffer[4016];  // +0x20 inline characters

    // The heap block is empty for a short text: its characters live inline.
    const char* Text() const
    {
        return m_dynamicBuffer._Myend == m_dynamicBuffer._Myfirst ? mBuffer : m_dynamicBuffer._Myfirst;
    }

    ~UrlText()
    {
        if (m_dynamicBuffer._Myfirst)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer._Myfirst);
            m_dynamicBuffer._Myfirst = 0;
            m_dynamicBuffer._Mylast = 0;
            m_dynamicBuffer._Myend = 0;
        }
    }
};

UrlText bnet_Status_BuildUrl(unsigned int productId);  // Builds the service URL
void bnet_BaseHttpRequest_AddBNETKey(void* request);              // Adds the BNET key to the request

namespace bnet
{
class GlobalInfo;
class HttpResponseInfo;

template <typename T>
class UniquePtr;

template <typename T, typename U>
class Callback;

template <typename T>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* host, const void* path, unsigned int flags,
                const CbBase& callback, bool async);
    virtual ~HttpRequest();
};

namespace Status
{
class ExtServerStatusResult;

class GetExtServerStatusRequest : public HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>
{
public:
    GetExtServerStatusRequest(GlobalInfo& info, unsigned int productId, const CbBase& callback);
};
}
}

// bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
//     bnet::GlobalInfo&, bnet::Status::ProductId,
//     bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>&)
// src: PDB 1.10.155
bnet::Status::GetExtServerStatusRequest::GetExtServerStatusRequest(
    GlobalInfo& info, unsigned int productId, const CbBase& callback)
    : HttpRequest<Callback<UniquePtr<ExtServerStatusResult>, HttpResponseInfo>>(
          0, &info, bnet_Status_BuildUrl(productId).Text(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
}
}   // namespace ns_bnet_Status_GetExtServerStatusRequest_ctor

// @f4 0x142695d90
namespace ns_bnet_Status_GetExtServerStatusRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    BNetResponseData* ptr;
    void* pad;
    UniquePtr(UniquePtr&& other) : ptr(other.ptr), pad(other.pad) { other.ptr = 0; other.pad = 0; }
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetScopedData {
    void* ptr;
    void (*deleter)(void*);

    BNetScopedData(void* node, uint64_t* errCode, void* errBuf);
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
    bnet::UniquePtr<bnet::BaseCallback> result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
void __fastcall bnet_HttpRequest_SetResponseInfo_Status(BNetHandler* self, BNetHttpResponse* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int __fastcall bnet_ElementNode_GetNode(void* json, const char* key, void** outNode);
void __fastcall bnet_Status_ExtServerStatusResultConverter_ConvertStatuses(BNetScopedData* self, void* node, uint64_t* errCode, void* errBuf) throw(...);
}

inline BNetScopedData::BNetScopedData(void* node, uint64_t* errCode, void* errBuf) {
    bnet_Status_ExtServerStatusResultConverter_ConvertStatuses(this, node, errCode, errBuf);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_Status(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    void* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in JSON");
        return this->MakeError(0x2000000000005ULL);
    }

    uint64_t parseErr;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    BNetScopedData holder(node, &parseErr, &errBuf);
    uint64_t err = parseErr;
    if (!holder.ptr || err != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(err);
    }

    this->result.ptr->statusCode = 0;
    BNetResponseData* res = this->result.ptr;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return static_cast<bnet::UniquePtr<bnet::BaseCallback>&&>(this->result);
}
}   // namespace ns_bnet_Status_GetExtServerStatusRequest_ApplyResponse
