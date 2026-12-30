// Functions of bnet/AccountLinkingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142650410
namespace ns_bnet_AccountLinkingRequest_ctor {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
struct LinkDetails {
    unsigned char prefix[8];
    unsigned platform;
    unsigned char alignment[4];
    const char* first;
    const char* last;
    const char* limit;
    size_t length;
    char inlineToken[1];
    const char* Token() const { return limit == first ? inlineToken : first; }
};
RequestString bnet_AccountUtil_GenerateLinkAccountUrl_ExternalAuthInfo(const char* route, const LinkDetails* details);
extern const char* bnet_ENDPOINT;
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
    void bnet_impl_JsonBuilder_ObjectBegin_char(const char* name);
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
class AccountLinkingResult;
typedef UniquePtr<AccountLinkingResult> AccountLinkingCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char*);
    void bnet_BaseHttpRequest_AddUserToken_User(const void*);
    void bnet_BaseHttpRequest_AddBEAMPlatform();
};
typedef HttpRequest<Callback<AccountLinkingCallbackValue,HttpResponseInfo> > AccountLinkingBase;
class AccountLinkingRequest : public AccountLinkingBase {
public:
    AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase& callback);
private:
    unsigned char storage[0x215d8 - sizeof(AccountLinkingBase)];
    RequestBodyWriter writer;
};
// src: bnet::AccountLinkingRequest RTTI, bound HTTP base and nested JSON token field.
AccountLinkingRequest::AccountLinkingRequest(const void* service, const void* session, const LinkDetails* details, int, const CbBase& callback)
    : AccountLinkingBase(1, service, bnet_AccountUtil_GenerateLinkAccountUrl_ExternalAuthInfo(bnet_ENDPOINT, details).Data(), 2, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken_User(session);
    bnet_BaseHttpRequest_AddBEAMPlatform();
    const char* token = details->Token();
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_ObjectBegin_char("payload");
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("token", token);
    writer.bnet_impl_JsonBuilder_ObjectEnd();
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
}
}   // namespace ns_bnet_AccountLinkingRequest_ctor

// @f4 0x142650b70
namespace ns_bnet_AccountLinkingRequest_ApplyResponse {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// Decoded token bytes.  src: f4decomp_symbols.json (LocalFixedString move constructor)
struct LocalFixedString {
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiBuffer[0x450 / 8];
};

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail
}  // namespace _impl

typedef _impl::_detail::FixedString<char, 0x400, 1, 1, _impl::StdAllocator<char> > MessageString;

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    LocalFixedString bnet_JsonSubString_str_1100_1() const;
    // Unescapes the text.
    MessageString bnet_JsonSubString_str_1024_1() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr() throw()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// The token kind of an HTTP error code.
inline int TokenKind(int aiError)
{
    switch (aiError) {
    case 0x4f4c:
        return 5;
    case 0x4f4d:
        return 4;
    case 0x4f4e:
        return 3;
    default:
        return 0;
    }
}

// A token and its kind.
struct Unknown_Token {
    Unknown_Token(LocalFixedString&& arBytes, int aiError) : kBytes(static_cast<LocalFixedString&&>(arBytes)), iKind(TokenKind(aiError)) {}
    Unknown_Token(Unknown_Token&& arOther) : kBytes(static_cast<LocalFixedString&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    LocalFixedString kBytes;   // 000
    int iKind;                      // 470
};

// The reply's data: the token, its kind and the message.
struct Unknown_Reply : Unknown_Token {
    Unknown_Reply(Unknown_Token&& arToken, bnet::MessageString&& arMessage)
        : Unknown_Token(static_cast<Unknown_Token&&>(arToken)), kMessage(static_cast<bnet::MessageString&&>(arMessage)) {}

    bnet::MessageString kMessage;   // 478
};

// Makes the reply's data on the SDK's heap.
inline Unknown_Reply* NewReply(Unknown_Token&& arToken, bnet::MessageString&& arMessage)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Reply)))
        Unknown_Reply(static_cast<Unknown_Token&&>(arToken), static_cast<bnet::MessageString&&>(arMessage));
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown_Reply> bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult(Unknown_Reply* apReply);

// Where a request's reply goes.
struct Unknown_Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData_AccountLinkingResult(bnet::UniquePtr<Unknown_Reply>&& arReply);

    char acHeader[0x28];
    uint64_t uiResult;      // 28
};

// What a request handler returns.
struct Unknown_Result {
    ~Unknown_Result();

    void* pData;
};

// A request's HTTP response.  src: f4decomp_symbols.json (ReqHandler::OnHttpError)
struct HttpResp {
    // The HTTP-level error code.
    int bnet_HttpResponse_GetCode();
    // Whether the request failed.
    bool bnet_HttpResponse_HasError();
    // The parsed reply.
    const bnet::ElementNode* bnet_HttpResponse_GetData();

    int iUnk00;
    int iStatus;    // 04
};

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
Unknown_Result bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountLinkingResult(Unknown_Callback** appCallback);

// "access_token", "message" and their "not found" messages.
extern const char str_access_token[];
extern const char str_access_token_not_found_in_Json[];
extern const char str_message[];
extern const char str_message_not_found_in_Json[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler::OnHttpError)
class ReqHandler {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Unknown_Result MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp* apResp);

    // Handles the token reply.
    Unknown_Result bnet_AccountLinkingRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the token reply: reports HTTP errors, decodes the access token and hands it over with the message.
// src: reasoned from the code (bnet SDK request handler)
Unknown_Result ReqHandler::bnet_AccountLinkingRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::StringRef kAccessToken;
    if (apResp->bnet_HttpResponse_GetData()->GetString(str_access_token, &kAccessToken) != bnet::ElementNode::kOK) {
        SetError(str_access_token_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kMessage;
    if (apResp->bnet_HttpResponse_GetData()->GetString(str_message, &kMessage) != bnet::ElementNode::kOK) {
        SetError(str_message_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    Unknown_Token kToken(kAccessToken.bnet_JsonSubString_str_1100_1(), apResp->bnet_HttpResponse_GetCode());
    m_pCallback->uiResult = uiResult;
    m_pCallback->bnet_Callback_SetData_AccountLinkingResult(bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult(NewReply(static_cast<Unknown_Token&&>(kToken), kMessage.bnet_JsonSubString_str_1024_1())));
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_AccountLinkingResult(&m_pCallback);
}
}   // namespace ns_bnet_AccountLinkingRequest_ApplyResponse
