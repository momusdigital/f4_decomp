// Functions of bnet/UgcListCategoriesRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x14262f850
namespace ns_bnet_UgcListCategoriesRequest_ctor {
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
RequestString bnet_UgcListCategoriesRequest_GenerateUrl(const void*, bool);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcListCategoriesResult;
typedef UniquePtr<UgcListCategoriesResult> UgcListCategoriesResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcListCategoriesResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
};
typedef HttpRequest<Callback<UgcListCategoriesResultCallbackValue,HttpResponseInfo> > UgcListCategoriesResultRequestBase;
class UgcListCategoriesRequest : public UgcListCategoriesResultRequestBase {
public:
    UgcListCategoriesRequest(const void* service, bool ccMod, const CbBase& callback);
};

// src: bnet::UgcListCategoriesRequest RTTI and the bound HTTP base constructor.
UgcListCategoriesRequest::UgcListCategoriesRequest(const void* service, bool ccMod, const CbBase& callback)
    : UgcListCategoriesResultRequestBase(6, service, bnet_UgcListCategoriesRequest_GenerateUrl(service, ccMod).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
}
}
}   // namespace ns_bnet_UgcListCategoriesRequest_ctor

// @f4 0x14262fec0
namespace ns_bnet_UgcListCategoriesRequest_ApplyResponse {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T* Fixed() { return reinterpret_cast<T*>(m_acFixed); }
    const T* Fixed() const { return m_acFixed; }
    T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }
    const T& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void resize(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    // Copies into a short text.
    __declspec(noalias) void bnet_JsonSubString_CopyTo_64_1(_impl::TextBuffer<0x50>* apText) const;

    const char* pText;
    size_t uiLength;
};

typedef _impl::FixedVector<StringRef, 40, 1, _impl::StdAllocator<StringRef> > StringRefArray;

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named array of strings.
    __declspec(noalias) ErrorCode GetSubStringArray(const char* apName, StringRefArray& arStrings) const;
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
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<bnet::_impl::TextBuffer<0x50>, 40, 1, bnet::_impl::StdAllocator<bnet::_impl::TextBuffer<0x50> > > Unknown_Categories;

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
    Unknown_Optional<bnet::UniquePtr<Unknown_Categories> > kData;     // 10
    uint64_t uiResult;                                                              // 28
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

// A position in the names (an unchecked iterator).
struct Unknown_NameIter {
    explicit Unknown_NameIter(const bnet::StringRef* apName) : pName(apName) {}

    const bnet::StringRef* pName;
};

// Copies a reply string into a short text.
__declspec(noalias) void bnet_JsonSubString_CopyTo_64_1(Unknown_NameIter aName, bnet::_impl::TextBuffer<0x50>* apText);

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcListCategoriesResult(Unknown_Callback** appCallback);

// str_platform_response_categories and its "not found" message.
extern const char str_platform_response_categories[];
extern const char str_platform_response_categories_not_found_i[];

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

    // Handles the categories reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcListCategoriesRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the categories reply: reports HTTP errors, reads the category names into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_UgcListCategoriesRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::StringRefArray kNames;
    if (apResp->bnet_HttpResponse_GetData()->GetSubStringArray(str_platform_response_categories, kNames) != bnet::ElementNode::kOK) {
        SetError(str_platform_response_categories_not_found_i);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult<Unknown_Categories> spCategories(
        new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Categories))) Unknown_Categories);
    size_t uiCount = kNames.size();
    Unknown_Categories* pCategories = spCategories.m_pObject;
    pCategories->resize(uiCount);
    for (size_t i = 0; i < uiCount; ++i) {
        bnet_JsonSubString_CopyTo_64_1(Unknown_NameIter(&kNames[i]), &(*pCategories)[i]);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown_Categories>&&>(spCategories);
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcListCategoriesResult(&m_pCallback);
}
}   // namespace ns_bnet_UgcListCategoriesRequest_ApplyResponse
