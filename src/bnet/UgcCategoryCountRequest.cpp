// Functions of bnet/UgcCategoryCountRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142625a70
namespace ns_bnet_UgcCategoryCountRequest_ctor {
struct CbBase;
namespace bnet {
    namespace _impl {
        template<class T> class StdAllocator;
        template<unsigned N, bool Expand, bool NullTerminate, class A> class FixedString;
        template<class T, unsigned N, bool Expand, class A> class FixedVector;
    }
    template<class T> class Count;
    template<class T> class UniquePtr;
    template<class T, class Info> class Callback;
    class HttpResponseInfo;
    template<class C> class HttpRequest {
    public:
        HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
        virtual ~HttpRequest();
        void bnet_BaseHttpRequest_AddBNETKey();
        void bnet_BaseHttpRequest_AddFingerprint();
        void bnet_BaseHttpRequest_AddLanguage();
    };
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > CategoryName;
    typedef Count<CategoryName> CategoryCount;
    typedef _impl::FixedVector<CategoryCount, 40, true, _impl::StdAllocator<CategoryCount> > CategoryCounts;
    typedef HttpRequest<Callback<UniquePtr<CategoryCounts>, HttpResponseInfo> > CountRequestBase;
}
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
struct RequestOptions {
    unsigned char prefix[0x1258];
    char field[1];
};
extern const char* bnet_UgcCategoryCountRequest_ENDPOINT;
RequestString bnet_UgcUtil_GenerateFilterUrl(const char*, const RequestOptions*, const char*);

namespace bnet {
    class UgcCategoryCountRequest : public CountRequestBase {
    public:
        UgcCategoryCountRequest(const void*, const RequestOptions*, const CbBase&);
    };

    // src: RTTI for bnet::UgcCategoryCountRequest
    UgcCategoryCountRequest::UgcCategoryCountRequest(const void* service, const RequestOptions* options,
        const CbBase& callback)
        : CountRequestBase(6, service, bnet_UgcUtil_GenerateFilterUrl(bnet_UgcCategoryCountRequest_ENDPOINT, options,
            options ? options->field : nullptr).Data(), 0, callback, false)
    {
        bnet_BaseHttpRequest_AddBNETKey();
        bnet_BaseHttpRequest_AddFingerprint();
        bnet_BaseHttpRequest_AddLanguage();
    }
}
}   // namespace ns_bnet_UgcCategoryCountRequest_ctor

// @f4 0x1426260d0
namespace ns_bnet_UgcCategoryCountRequest_ApplyResponse {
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
    const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    const T* begin() const { return !UsesFixed() ? m_pFirst : Fixed(); }
    const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }
    __forceinline T& back() { return !UsesFixed() ? m_pFirst[m_uiSize - 1] : Fixed()[m_uiSize - 1]; }

    // Appends a copy.
    void push_back(const T& arValue);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into a short string.
    void bnet_JsonSubString_CopyTo_64_1(_impl::HeapString<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};


// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode GetInteger(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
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
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Count : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Count(T* apObject);
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

}  // namespace bnet

// A category: its name and how many items it holds.
struct Unknown_Category {
    Unknown_Category() : iCount(-1) {}

    bnet::_impl::HeapString<0x40> kName;    // 00
    int iCount;                             // 60
};

typedef bnet::_impl::FixedVector<Unknown_Category, 40, 1, bnet::_impl::StdAllocator<Unknown_Category> > Unknown_Categories;
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 64, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown_Nodes;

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

// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_Count(Unknown_Callback** appCallback);

// "platform.response.categories", "count", "name" and their "not found" messages.
extern const char str_platform_response_categories[];
extern const char str_platform_response_categories_not_found_i[];
extern const char str_count[];
extern const char str_count_not_found_in_Json[];
extern const char str_name[];
extern const char str_name_not_found_in_Json[];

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
    bnet::UniquePtr<bnet::BaseCallback> bnet_UgcCategoryCountRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the categories reply: reports HTTP errors, reads each category's count and name into a new list and hands it over.
// src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_UgcCategoryCountRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    Unknown_Nodes kNodes;
    if (apResp->bnet_HttpResponse_GetData()->GetElementNodeArray(str_platform_response_categories, kNodes) != bnet::ElementNode::kOK) {
        SetError(str_platform_response_categories_not_found_i);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Count<Unknown_Categories> spCategories(
        new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Categories))) Unknown_Categories);
    Unknown_Categories* pCategories = spCategories.m_pObject;
    for (const bnet::ElementNode* const* pNode = kNodes.begin(), * const* pEnd = kNodes.end(); pNode != pEnd; ++pNode) {
        pCategories->push_back(Unknown_Category());
        int iCount = 0;
        if ((*pNode)->GetInteger(str_count, &iCount) != bnet::ElementNode::kOK) {
            SetError(str_count_not_found_in_Json);
            return MakeResult(0x0002000000000005ull);
        }
        pCategories->back().iCount = iCount;
        bnet::StringRef kName;
        if ((*pNode)->GetString(str_name, &kName) != bnet::ElementNode::kOK) {
            SetError(str_name_not_found_in_Json);
            return MakeResult(0x0002000000000005ull);
        }
        kName.bnet_JsonSubString_CopyTo_64_1(&pCategories->back().kName);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown_Categories>&&>(spCategories);
    return bnet_impl_UniquePtrFactory_StaticCast_Count(&m_pCallback);
}
}   // namespace ns_bnet_UgcCategoryCountRequest_ApplyResponse
