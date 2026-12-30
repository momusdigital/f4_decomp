// Functions of bnet/Ugc/ListProductsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142635ef0
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// A view of a string in a reply.  src: f4decomp_symbols.json (TransformPlatformNames)
struct TextRange {
    const char* pText;
    size_t uiLength;
};

// A product id: a string with room for 0x80 characters.
struct Unknown_Product {
    uint64_t auiData[0xa0 / 8];
};

// Unescapes a product name into a product id.
struct Unknown_ParseProduct {
};

// A position in the names (an unchecked iterator).
struct Unknown_NameIter {
    const TextRange* pName;
};

// Unescapes every product name into the output (std::_Transform1).
__declspec(noalias) Unknown_Product* std_Transform(Unknown_NameIter aFirst, Unknown_NameIter aLast, Unknown_Product* apOut, Unknown_ParseProduct aParse);

// std::transform: unescapes the names in the range, when there are any.
inline Unknown_Product* Transform(const TextRange* apFirst, const TextRange* apLast, Unknown_Product* apOut, Unknown_ParseProduct aParse)
{
    if (apFirst != apLast) {
        Unknown_NameIter kFirst = {apFirst};
        Unknown_NameIter kLast = {apLast};
        return std_Transform(kFirst, kLast, apOut, aParse);
    }
    return apOut;
}

// A vector of product ids with room for eight inline.
class Unknown_Products {
public:
    Unknown_Products() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    Unknown_Product* data() { return !UsesFixed() ? m_pFirst : m_akFixed; }

    // Resizes to the count.
    __declspec(noalias) void bnet_impl_FixedVector_resize_128_8(size_t auiCount);

    Unknown_Product* m_pFirst;      // 00
    Unknown_Product* m_pLast;       // 08
    Unknown_Product* m_pEnd;        // 10
    size_t m_uiSize;                        // 18
    Unknown_Product m_akFixed[8];   // 20
};

namespace bnet {

// A vector of text ranges with room for eight inline.
struct Unknown_Names {
    Unknown_Names() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~Unknown_Names()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    bool UsesFixed() const { return m_pFirst == m_pLast; }
    const TextRange* Fixed() const { return reinterpret_cast<const TextRange*>(m_acFixed); }
    const TextRange* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const TextRange* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    TextRange* m_pFirst;        // 00
    TextRange* m_pLast;         // 08
    TextRange* m_pEnd;          // 10
    size_t m_uiSize;            // 18
    char m_acFixed[8 * sizeof(TextRange)];   // 20
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode GetNode(const char* apName, const ElementNode** appChild) const;
    // Reads the named array of strings.
    __declspec(noalias) ErrorCode GetSubStringArray(const char* apName, Unknown_Names& arNames) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T* m_pObject;
    Deleter m_pDeleter;
};

class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_128_8 : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_128_8(T* apObject);
};

}  // namespace bnet

// A value that may be unset.
template <class T>
struct Unknown_Optional {
    Unknown_Optional& operator=(T&& arValue)
    {
        bSet = true;
        tValue = static_cast<T&&>(arValue);
        return *this;
    }

    bool bSet;
    T tValue;
};

// Where a request's reply goes: the parsed data and the result.
struct Unknown_Callback {
    char acHeader[0x10];
    Unknown_Optional<bnet::UniquePtr<Unknown_Products> > kData;     // 10
    uint64_t uiResult;                                                  // 28
};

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
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_128_8(Unknown_Callback** appCallback);

// "platform.response", "products" and the "not found" messages.
extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];
extern const char str_products[];
extern const char str_platforms_not_found_or_invalid_in_respon[];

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

    // Handles the products reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_Ugc_ListProductsRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the products reply: reports HTTP errors, parses the product names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_Ugc_ListProductsRequest_ApplyResponse(HttpResp* apResp)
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
    bnet::Unknown_Names kNames;
    if (pResponse->GetSubStringArray(str_products, kNames) != bnet::ElementNode::kOK) {
        SetError(str_platforms_not_found_or_invalid_in_respon);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_128_8<Unknown_Products> spPlatforms(
        new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Products))) Unknown_Products);
    Unknown_Products* pPlatforms = spPlatforms.m_pObject;
    pPlatforms->bnet_impl_FixedVector_resize_128_8(kNames.m_uiSize);
    Transform(kNames.begin(), kNames.end(), pPlatforms->data(), Unknown_ParseProduct());
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown_Products>&&>(spPlatforms);
    return bnet_impl_UniquePtrFactory_StaticCast_128_8(&m_pCallback);
}
