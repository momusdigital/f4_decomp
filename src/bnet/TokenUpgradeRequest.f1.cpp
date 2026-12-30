// Functions of bnet/TokenUpgradeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1426c43f0
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// Decoded token bytes.  src: f4decomp_symbols.json (FixedString move constructor)
struct FixedString {
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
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

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Decodes the token bytes.
    FixedString bnet_JsonSubString_str_1100_1() const;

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
    // Reads the named bool child.
    ErrorCode GetBool(const char* apName, bool* apValue) const;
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
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

}  // namespace bnet

// A token and its kind.
struct Unknown_Token {
    Unknown_Token(FixedString&& arBytes, int aiKind) : kBytes(static_cast<FixedString&&>(arBytes)), iKind(aiKind) {}
    Unknown_Token(Unknown_Token&& arOther) : kBytes(static_cast<FixedString&&>(arOther.kBytes)), iKind(arOther.iKind) {}

    FixedString kBytes;   // 000
    int iKind;                      // 470
};

// A token whose kind comes from an HTTP error code (the SDK's out-of-line constructor).
struct Unknown_TokenTemp_bnet_AccessToken_ctor_int : Unknown_Token {
    Unknown_TokenTemp_bnet_AccessToken_ctor_int(FixedString&& arBytes, int aiError);
};

// The reply's data: the token, its kind and whether the account was upgraded.
struct Unknown_Reply : Unknown_Token {
    Unknown_Reply(Unknown_Token&& arToken, const bool& abUpgraded)
        : Unknown_Token(static_cast<Unknown_Token&&>(arToken)), bUpgraded(abUpgraded) {}

    bool bUpgraded;     // 478
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown_Reply* NewReply(Unknown_Token&& arToken, const bool& abUpgraded)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Reply)))
        Unknown_Reply(static_cast<Unknown_Token&&>(arToken), abUpgraded);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown_Reply> bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult(Unknown_Reply* apReply);

// Where a request's reply goes.
struct Unknown_Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData_UpgradeTokenResult(bnet::UniquePtr<Unknown_Reply>&& arReply);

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
Unknown_Result bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UpgradeTokenResult(Unknown_Callback** appCallback);

// "access_token", "upgraded" and their "not found" messages.
extern const char str_access_token[];
extern const char str_access_token_not_found_in_Json[];
extern const char str_upgraded[];
extern const char str_upgraded_not_found_in_Json[];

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

    // Handles the upgrade reply.
    Unknown_Result bnet_TokenUpgradeRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
    char acData2[0x18];
    int m_iTokenKind;                           // 22668
};

// Handles the upgrade reply: reports HTTP errors, decodes the access token and hands it over with the upgraded flag.
// src: reasoned from the code (bnet SDK request handler)
Unknown_Result ReqHandler::bnet_TokenUpgradeRequest_ApplyResponse(HttpResp* apResp)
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
    bool bUpgraded = false;
    if (apResp->bnet_HttpResponse_GetData()->GetBool(str_upgraded, &bUpgraded) != bnet::ElementNode::kOK) {
        SetError(str_upgraded_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    m_pCallback->uiResult = uiResult;
    if (bUpgraded) {
        Unknown_Token kToken(kAccessToken.bnet_JsonSubString_str_1100_1(), m_iTokenKind);
        m_pCallback->bnet_Callback_SetData_UpgradeTokenResult(bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult(NewReply(static_cast<Unknown_Token&&>(kToken), bUpgraded)));
    } else {
        Unknown_TokenTemp_bnet_AccessToken_ctor_int kToken(kAccessToken.bnet_JsonSubString_str_1100_1(), apResp->bnet_HttpResponse_GetCode());
        m_pCallback->bnet_Callback_SetData_UpgradeTokenResult(bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult(NewReply(static_cast<Unknown_Token&&>(kToken), bUpgraded)));
    }
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UpgradeTokenResult(&m_pCallback);
}
