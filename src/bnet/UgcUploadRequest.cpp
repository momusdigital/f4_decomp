// Functions of bnet/UgcUploadRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <xmemory>
#include <stdint.h>
#include <vector>
#include <string.h>

// @f4 0x142627d20
namespace ns_bnet_UgcUploadRequest_ctor {
struct CbBase;
extern const char str_x_ugc_content_id[];
extern const char str_X_Filename[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace UgcType { enum UploadStatus : int; }
typedef UgcType::UploadStatus UploadResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UploadResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void*, bool);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<UploadResult,HttpResponseInfo> > UploadRequestBase;
struct UploadBytes {
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;
    UploadBytes() : first(nullptr), last(nullptr), limit(nullptr) {}
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(size_t size);
};
typedef Callback<UgcType::UploadStatus, HttpResponseInfo> UploadCallback;
template<class C> class UgcUploadRequest;
template<> class UgcUploadRequest<UploadCallback> : public UploadRequestBase {
public:
    UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase& callback);
private:
    unsigned char storage[0x22668 - sizeof(UploadRequestBase)];
    UploadBytes bytes;
    void bnet_BaseHttpRequest_AddHeader_wchar_t_17_char(const char*, const char* const*);
    void bnet_BaseHttpRequest_AddHeader_wchar_t_11_char(const char*, const char* const*);
};
// src: request RTTI, header keys and the byte vector used for the upload.
UgcUploadRequest<UploadCallback>::UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase& callback)
    : UploadRequestBase(6, service, endpoint, 1, callback, true)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User_bool(options, true);
    bnet_BaseHttpRequest_AddHeader_wchar_t_17_char(str_x_ugc_content_id, &firstHeader);
    bnet_BaseHttpRequest_AddHeader_wchar_t_11_char(str_X_Filename, &secondHeader);
    bnet_BaseHttpRequest_AddContentType("application/octet-stream");
    bytes.std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(size);
    memcpy(bytes.first, data, size);
}
}
}   // namespace ns_bnet_UgcUploadRequest_ctor

// @f4 0x142627f90
namespace ns_bnet_UgcUploadRequest_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

namespace bnet
{
    class HttpResponseInfo;

    class UgcType
    {
    public:
        enum UploadStatus { UploadStatus_None = 0 };
    };

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();
        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_bnet_UgcUploadRequest_dtor : public HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >
    {
    public:
        void bnet_UgcUploadRequest_dtor();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_bnet_UgcUploadRequest_dtor::bnet_UgcUploadRequest_dtor()
    {
        if (extraBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >;
}
}   // namespace ns_bnet_UgcUploadRequest_dtor

// @f4 0x142628580
namespace ns_bnet_UgcUploadRequest_ApplyResponse {
struct HttpResp {
    unsigned int transportState;
    int status;
};

class ReqHandler {
public:
    void OnHttpError(HttpResp*);
};

int bnet_HttpResponse_GetCode(const HttpResp*);
bool bnet_HttpResponse_HasError(const HttpResp*);
unsigned __int64 bnet_StatusCodeToUslError(int, int);

namespace bnet {

class BaseCallback;

template<class T>
class UniquePtr {
public:
    T* pointer;
    UniquePtr(UniquePtr&&);
    ~UniquePtr();
};

struct UploadCallback {
    unsigned char callbackBase[16];
    bool hasStatus;
    unsigned int status;
    unsigned __int64 error;
    void SetStatus(unsigned int value) {
        hasStatus = true;
        status = value;
    }
};

}

bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_UgcType(bnet::UniquePtr<bnet::UploadCallback>&&);

namespace bnet {

template<class Callback>
class UgcUploadRequest {
public:
    virtual ~UgcUploadRequest();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual UniquePtr<BaseCallback> OnError(unsigned __int64);

    unsigned char requestState[0x22640];
    UniquePtr<Callback> callback;

    UniquePtr<BaseCallback> ApplyResponse(HttpResp&& response);
};

// src: RTTI ?$UgcUploadRequest@V?$Callback@W4UploadStatus@UgcType@bnet@@VHttpResponseInfo@3@@bnet@@@bnet
template<>
UniquePtr<BaseCallback> UgcUploadRequest<UploadCallback>::ApplyResponse(HttpResp&& response) {
    reinterpret_cast<ReqHandler*>(this)->OnHttpError(&response);
    int status = response.status;
    int code = bnet_HttpResponse_GetCode(&response);
    unsigned __int64 error = bnet_StatusCodeToUslError(status, code);
    if (bnet_HttpResponse_HasError(&response)) {
        if (response.status == 403) {
            callback.pointer->SetStatus(25);
        } else {
            callback.pointer->SetStatus(26);
        }
        return OnError(error);
    }
    callback.pointer->error = error;
    callback.pointer->SetStatus(24);
    return bnet_impl_UniquePtrFactory_StaticCast_UgcType(static_cast<UniquePtr<UploadCallback>&&>(callback));
}

}
}   // namespace ns_bnet_UgcUploadRequest_ApplyResponse

// @f4 0x1426286e0
struct Obj {
    char m_pad_0x0[0x22668];
    void* m_value;
};

void* bnet_UgcUploadRequest_GetBody(Obj* self) { return self->m_value; }

// @f4 0x142628700
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint64_t SubtractQwordFieldsAt22670And22668(const uint64_t* fields) {
    return fields[17614] - fields[17613];
}
