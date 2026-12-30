// Functions of bnet/VerifyFingerprintRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265d100
namespace ns_bnet_VerifyFingerprintRequest_dtor {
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
}   // namespace ns_bnet_VerifyFingerprintRequest_dtor

// @f4 0x14265d1e0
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

// src: RTTI bnet::VerifyFingerprintRequest, slot 3. Method name inferred from CheckEmailRequest.
bnet::CallbackOwner bnet::VerifyFingerprintRequest::HandleResponse(HttpResp& response, void* pUnknown)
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

    bool added = false;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(&response), "added", &added))
    {
        Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
        current->hasData = true;
        current->added = false;
        UnknownVirtual30("\"added\" not found in Json");
        return FinishWithError((BNetError)0x2000000000005ULL);
    }

    callbackOwner.pObject->result = result;
    Callback<bool, HttpResponseInfo>* current = callbackOwner.pObject;
    current->hasData = true;
    current->added = added;
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(callbackOwner);
}

// @f4 0x14265d2f0
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

extern char str_Possible_causes_Fingerprint_signature_al[];
extern char str_Possible_causes_Invalid_or_missing_X_Acc[];
extern char str_Possible_causes_Empty_or_malformed_JSON_2[];

const char* bnet_BaseHttpRequest_GetAdditionalInfo(AddFingerprintRequest*, int, void*);

const char* bnet_VerifyFingerprintRequest_GetAdditionalInfo(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return str_Possible_causes_Empty_or_malformed_JSON_2;
    case 0x191:
        return str_Possible_causes_Invalid_or_missing_X_Acc;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return str_Possible_causes_Fingerprint_signature_al;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x248);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}
