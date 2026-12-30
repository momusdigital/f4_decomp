// Functions of bnet/AcceptLegalDocumentsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>

// @f4 0x14264c9b0
namespace ns_bnet_AcceptLegalDocumentsRequest_dtor {
// src: solved twin 0x14264c950

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequestBase_bnet_BaseHttpRequest_dtor();

        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();

        char data[0x1070];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();

        Buffer_bnet_impl_JsonBuilder_dtor buffer;     // +0x215d8
        void* callbackContext;           // +0x22648
        void (*callbackRelease)(void*);  // +0x22650
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    template class HttpRequest<Callback<bool, HttpResponseInfo> >;
}
}   // namespace ns_bnet_AcceptLegalDocumentsRequest_dtor

// @f4 0x14264cc10
namespace ns_bnet_AcceptLegalDocumentsRequest_ApplyResponse {
struct HttpResp
{
    int responseKind; // inferred
    int httpStatus;
};

namespace bnet
{
    enum BNetError : uint64_t;

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
    };

    class HttpResponseInfo;
    template<class T, class Info> class Callback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool hasData;
        T added;
        BNetError result;
    };

    // The owner carries both the callback and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        ~UniquePtr();
    };

    typedef UniquePtr<BaseCallback> CallbackOwner;

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedStorage
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N]; // Inline elements used until the container grows.
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;
    };

    struct HttpHeader
    {
        FixedStorage<wchar_t, 48> name;
        FixedStorage<wchar_t, 4048> value;
    };

    struct JsonLevel
    {
        int kind;
        bool needsComma;
    };

    class BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
        // Slot 8 reads the error recorded by the request. Method names are inferred.
        virtual BNetError GetError();
        virtual void UnknownVirtual10();
        virtual CallbackOwner HandleResponse(HttpResp& response, void* pUnknown) = 0;
        virtual CallbackOwner FinishWithError(BNetError result) = 0;
        virtual const char* UnknownVirtual28(int httpStatus, int platformStatus);
        virtual void UnknownVirtual30(const char* pMessage);

        OptionalValue<unsigned> service;
        OptionalValue<FixedStorage<char, 128> > host;
        uint16_t port;
        OptionalValue<FixedStorage<char, 128> > uiUnknownC0; // meaning unknown
        void* connectionProvider;
        uint64_t uiUnknown170; // meaning unknown
        void* session;
        void* connection;
        bool secure;
        uint64_t connectionResult;
        unsigned uiUnknown198; // meaning unknown
        FixedStorage<wchar_t, 2000> url;
        FixedStorage<const wchar_t*, 3> acceptedTypes;
        FixedStorage<HttpHeader, 16> headers;
        bool uiUnknown215B8; // meaning unknown
        const void* context;
        bool uiUnknown215C8; // meaning unknown
        bool uiUnknown215C9; // meaning unknown
        int64_t deadline;
    };

    template<class C> class HttpRequest : public BaseHttpRequest
    {
    public:
        virtual CallbackOwner FinishWithError(BNetError result);
        FixedStorage<char, 4096> json;
        FixedStorage<JsonLevel, 6> levels;
        UniquePtr<C> callbackOwner;
    };

    class VerifyFingerprintRequest : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp& response, void* pUnknown);
    };

    // The request class whose response handler reads "accepted" (vtable slot 3; class name unknown).
    class AcceptRequest : public HttpRequest<Callback<bool, HttpResponseInfo>>
    {
    public:
        CallbackOwner bnet_AcceptLegalDocumentsRequest_ApplyResponse(HttpResp& response, void* pUnknown);
    };
}

// Placeholder class from the symbol map; its handler works on the request object itself.
struct ReqHandler
{
    void OnHttpError(HttpResp* pResponse);
};
int bnet_HttpResponse_GetCode(HttpResp* pResponse);
bnet::BNetError bnet_StatusCodeToUslError(int httpStatus, int platformStatus);
bool bnet_HttpResponse_HasError(HttpResp* pResponse);
void* bnet_HttpResponse_GetData(HttpResp* pResponse);
int bnet_ElementNode_GetBool(void* pJson, const char* pKey, bool* pValue);

bnet::CallbackOwner bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(bnet::UniquePtr<bnet::Callback<bool, bnet::HttpResponseInfo> >& owner);

// src: reasoned - twin of bnet::VerifyFingerprintRequest slot 3 (0x14265d1e0), reads the "accepted" flag; class name unknown.
bnet::CallbackOwner bnet::AcceptRequest::bnet_AcceptLegalDocumentsRequest_ApplyResponse(HttpResp& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(&response));
    if (bnet_HttpResponse_HasError(&response))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        return FinishWithError(result);
    }

    bool accepted = false;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "accepted", &accepted))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"accepted\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = accepted;
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(callbackOwner);
}
}   // namespace ns_bnet_AcceptLegalDocumentsRequest_ApplyResponse

// @f4 0x14264cd40
struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char str_Possible_causes_Missing_request_paramete[];
extern const char str_Possible_causes_Account_is_disabled_Pass[];
extern const char *bnet_BaseHttpRequest_GetAdditionalInfo(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return str_Possible_causes_Missing_request_paramete;
  case 401:
    return str_Possible_causes_Account_is_disabled_Pass;
  default:
    return 0;
  }
}

const char *bnet_AcceptLegalDocumentsRequest_GetAdditionalInfo(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return bnet_BaseHttpRequest_GetAdditionalInfo(self, statusCode, errorCode);
}
