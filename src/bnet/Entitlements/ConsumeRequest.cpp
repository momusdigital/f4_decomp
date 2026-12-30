// Functions of bnet/Entitlements/ConsumeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x142672860
namespace ns_bnet_Entitlements_ConsumeRequest_ctor {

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
RequestString bnet_Entitlements_BuildUrl_2(unsigned product);
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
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
namespace Entitlements { class ConsumeResponse; }
typedef Entitlements::ConsumeResponse ConsumeRequestResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const void*);
    void bnet_BaseHttpRequest_AddContentType(const char*);
};
typedef HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > ConsumeRequestBase;
namespace Entitlements {
class ConsumeRequest : public ConsumeRequestBase {
public:
    ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ConsumeRequestBase)];
    RequestBodyWriter writer;
};
// src: entitlement request RTTI and the optional consumptionSource JSON field.
ConsumeRequest::ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase& callback)
    : ConsumeRequestBase(4, service, bnet_Entitlements_BuildUrl_2(product).Data(), 2, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddUserToken_User(options);
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    if (consumptionSource && strlen(consumptionSource)) {
        writer.bnet_impl_JsonBuilder_ObjectBegin();
        writer.bnet_impl_JsonBuilder_AddKeyValue_char("consumptionSource", consumptionSource);
        writer.bnet_impl_JsonBuilder_ObjectEnd();
    }
}
}
}
}   // namespace ns_bnet_Entitlements_ConsumeRequest_ctor

// @f4 0x142673d40
namespace ns_bnet_Entitlements_ConsumeRequest_ApplyResponse {
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

template <class T> class UniquePtr;

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};

namespace _impl {

// A string with inline room; longer text goes to the heap part (layout only).  src: bnet SDK (mangled names)
template <size_t Capacity>
struct StringData {
    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer (layout only).
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A fixed vector's header and its inline room (layout only).
template <size_t FixedBytes>
struct VectorData {
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    size_t m_uiSize;
    uint64_t m_auiFixed[FixedBytes / 8];
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode GetNode(const char* apName, const ElementNode** appChild) const;
};

}  // namespace bnet

// The product details of a reply.  src: layout from its constructor (bnet_EntitlementsType_Entitlement_ctor)
struct Unknown_Details {
    uint64_t uiUnk000;                              // 000
    bnet::_impl::StringData<0x38> kUnk008;          // 008
    bnet::_impl::StringData<0xd0> kUnk060;          // 060
    bnet::_impl::StringData<0x40> kUnk150;          // 150
    bnet::_impl::StringData<0x40> kUnk1b0;          // 1b0
    bnet::_impl::StringData<0x40> kUnk210;          // 210
    bnet::_impl::StringData<0x38> kUnk270;          // 270
    bnet::_impl::StringData<0x50> kUnk2c8;          // 2c8
    bnet::_impl::TextBuffer<0x100> kUnk338;         // 338
    uint64_t uiUnk448;                              // 448
    bnet::_impl::VectorData<0x20> kUnk450;          // 450
    bnet::_impl::VectorData<0x20> kUnk490;          // 490
};

// A product of a reply.  src: f4decomp_symbols.json (Object destructor), layout from its constructor
struct Object {
    ~Object();

    uint64_t auiUnk000[2];                          // 000
    bnet::_impl::StringData<0x38> kUnk010;          // 010
    Unknown_Details kDetails;               // 068
    bnet::_impl::StringData<0x30> kUnk538;          // 538
    bnet::_impl::StringData<0x28> kUnk588;          // 588
    bnet::_impl::StringData<0x28> kUnk5d0;          // 5d0
    bnet::_impl::TextBuffer<0x100> kUnk618;         // 618
};

// The product, built by the SDK's out-of-line constructor.
struct Unknown_Product_bnet_EntitlementsType_BaseMapping_ctor : Object {
    Unknown_Product_bnet_EntitlementsType_BaseMapping_ctor();
};

// Copies a product (its out-of-line assignment).
void bnet_EntitlementsType_BaseMapping_operator_assign(Object* apProduct, const Object* apOther);

// A product name string.
struct Unknown_Name {
    Unknown_Name() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown_Name()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown_Name& operator=(const Unknown_Name& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        bnet_impl_detail_FixedString_Append_33_uint64(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void bnet_impl_detail_FixedString_Append_33_uint64(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// A product id string.
struct Unknown_Id {
    Unknown_Id() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~Unknown_Id()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

    Unknown_Id& operator=(const Unknown_Id& arOther)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        m_pLast = m_pFirst;
        bnet_impl_detail_FixedString_Append_40_uint64(arOther.c_str(), arOther.m_uiSize);
        return *this;
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const char* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    // Appends text.
    void bnet_impl_detail_FixedString_Append_40_uint64(const char* apText, size_t auiLength);

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

// The reply's data: the product, a flag and two strings.
struct Unknown_Info {
    __forceinline ~Unknown_Info() {}

    Unknown_Info& operator=(const Unknown_Info& arOther)
    {
        bnet_EntitlementsType_BaseMapping_operator_assign(&kProduct, &arOther.kProduct);
        bUnk728 = arOther.bUnk728;
        kName = arOther.kName;
        kId = arOther.kId;
        return *this;
    }

    Unknown_Product_bnet_EntitlementsType_BaseMapping_ctor kProduct;     // 000
    bool bUnk728;                                       // 728
    Unknown_Name kName;                         // 730
    Unknown_Id kId;                             // 778
};

// A value that may be unset.
template <class T>
struct Unknown_Optional {
    Unknown_Optional& operator=(const T& arValue)
    {
        bSet = true;
        tValue = arValue;
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown_Callback {
    char acHeader[0x10];
    Unknown_Optional<Unknown_Info> kData;   // 010
    uint64_t uiResult;                                      // 7d8
};

typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;

// Parses a product element.
void bnet_Entitlements_Converter_ConvertConsumeResponse(const bnet::ElementNode* apNode, Unknown_Info* apInfo, uint64_t* apError,
    Unknown_ErrorText* apErrorText, bool abUnk);

// What a request handler returns.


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
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(Unknown_Callback** appCallback);

// "platform.response" and its "not found" message.
extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];

// A request handler.  src: f4decomp_symbols.json (ReqHandler::OnHttpError)
class ReqHandler {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeResult(uint64_t auiResult);
    virtual void Unk28();
    virtual void SetError(const char* apMessage);

    void OnHttpError(HttpResp* apResp);

    // Handles the product reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_Entitlements_ConsumeRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the product reply: reports HTTP errors, parses the product and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_Entitlements_ConsumeRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    const bnet::ElementNode* pResponse;
    if (apResp->bnet_HttpResponse_GetData()->GetNode(str_platform_response, &pResponse) != bnet::ElementNode::kOK) {
        SetError(str_platform_response_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    Unknown_Info kInfo;
    uint64_t uiError = 0;
    Unknown_ErrorText kErrorText;
    bnet_Entitlements_Converter_ConvertConsumeResponse(pResponse, &kInfo, &uiError, &kErrorText, false);
    if (uiError != 0) {
        SetError(kErrorText.m_acBuffer);
        return MakeResult(uiError);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = kInfo;
    return bnet_impl_UniquePtrFactory_StaticCast_ConsumeResponse(&m_pCallback);
}
}   // namespace ns_bnet_Entitlements_ConsumeRequest_ApplyResponse
