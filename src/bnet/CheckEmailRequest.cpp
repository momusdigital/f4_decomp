// Functions of bnet/CheckEmailRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14265e7d0
namespace ns_bnet_CheckEmailRequest_dtor {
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
}   // namespace ns_bnet_CheckEmailRequest_dtor

// @f4 0x14265e8b0
struct HttpResp
{
    int uiUnknown00; // meaning unknown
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

    class ResendVerificationCallback : public BaseCallback
    {
    public:
        uint64_t operationId;
        bool m_dataSet;
        bool valid;
        BNetError result;
    };

    // Owner of a callback; moving it hands over the object and its deleter.
    template<class T> struct UniquePtr
    {
        T* pObject;
        void (*pDeleter)(void*);
        template<class U> UniquePtr(UniquePtr<U>&& kOther)
        {
            pObject = kOther.pObject;
            pDeleter = kOther.pDeleter;
            kOther.pObject = 0;
            kOther.pDeleter = 0;
        }
        ~UniquePtr()
        {
            if (pDeleter)
                pDeleter(pObject);
            pObject = 0;
        }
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

    class CheckEmailRequest : public HttpRequest<ResendVerificationCallback>
    {
    public:
        virtual CallbackOwner HandleResponse(HttpResp& response, void* pUnknown);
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

// src: RTTI bnet::CheckEmailRequest, virtual slot 3 (method name inferred from the sibling request classes)
bnet::CallbackOwner bnet::CheckEmailRequest::HandleResponse(HttpResp& response, void* pUnknown)
{
    reinterpret_cast<ReqHandler*>(this)->OnHttpError(&response);
    int httpStatus = response.httpStatus;
    BNetError result = bnet_StatusCodeToUslError(httpStatus, bnet_HttpResponse_GetCode(&response));
    if (bnet_HttpResponse_HasError(&response) && result != (BNetError)0x400000000001dULL && result != (BNetError)0x4000000000020ULL)
    {
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError(result);
    }
    bool valid;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "valid", &valid))
    {
        UnknownVirtual30("\"status\" not found in JSON");
        ResendVerificationCallback* current = callbackOwner.pObject;
        current->m_dataSet = true;
        current->valid = false;
        return FinishWithError((BNetError)0x2000000000005ULL);
    }
    ResendVerificationCallback* current = callbackOwner.pObject;
    current->m_dataSet = true;
    current->valid = valid;
    callbackOwner.pObject->result = (BNetError)0;
    return static_cast<UniquePtr<ResendVerificationCallback>&&>(callbackOwner);
}
