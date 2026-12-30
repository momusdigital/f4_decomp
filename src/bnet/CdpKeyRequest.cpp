// Functions of bnet/CdpKeyRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14269d010
namespace ns_bnet_CdpKeyRequest_ctor {
struct CbBase;
unsigned long long bnet_impl_StringUtil_CodePointLength_char(const char* s);
struct Container;

struct RequestArg { char pad0[0x30]; char a[0x40]; char b[1]; };
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// Small-string holder: points at its own inline buffer when the end marker matches the data pointer.
struct StrNode {
    const char* data;
    const char* reserved08;
    const char* inlineMarker;
    const char* reserved18;
    char inlineBuf[0x100];
    StrNode() {}
    const char* c_str() const { return inlineMarker == data ? inlineBuf : data; }
    ~StrNode()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper((void*)data);
            data = 0;
            reserved08 = 0;
            inlineMarker = 0;
        }
    }
};

struct FixedWString {
    wchar_t* begin;
    wchar_t* reserved;
    wchar_t* end;
    unsigned long long length;
    wchar_t inlineBuf[4048];
    FixedWString() { begin = 0; end = 0; length = 0; inlineBuf[0] = 0; reserved = 0; }
    ~FixedWString() { if (begin) bnet_impl_detail_ToValue_ctor_helper(begin); }
    void AssignChar(const char* s, unsigned long long n);
    const wchar_t* chars() const { return (unsigned long long)(end - begin) > 0 ? begin : inlineBuf; }
};

struct WideTemp : FixedWString {
    explicit WideTemp(const char* s) { AssignChar(s, bnet_impl_StringUtil_CodePointLength_char(s) + 1); }
};

struct SessionInfo {
    char pad0[0xea8];
    const char* tokenData;
    const char* tokenReserved;
    const char* tokenMarker;
    const char* tokenReserved2;
    char tokenInline[16];
};

namespace bnet {
class CdpKeyResult;
class HttpResponseInfo;
template <class T, class U> class Callback;
template <class T> class UniquePtr;
template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int type, const void* a, const void* b, unsigned int c, const CbBase& cb, bool d);
    virtual ~HttpRequest();
};
struct CdpKeyRequest : HttpRequest<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo> > {
    CdpKeyRequest(const void* url, SessionInfo* session, const struct RequestArg* src, unsigned int flags, const CbBase& cb);
    virtual ~CdpKeyRequest();
};
}

StrNode bnet_CdpKeyRequest_GetEndpoint(const void* a, const void* b);
void bnet_CdpUtil_AddCommonHeaders(void* self, const void* a, unsigned int b);
void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(FixedWString* s, const wchar_t* p, unsigned long long n);
void AppendKV(Container* c, const void* k, const void* v);
extern char str_Authorization[];

inline void AppendValue(FixedWString& dst, const FixedWString& v)
{
    bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(&dst, v.chars(), v.length);
}

// src: RTTI (bnet::CdpKeyRequest vtable); constructor at 0x14269d010
bnet::CdpKeyRequest::CdpKeyRequest(const void* url, SessionInfo* session, const RequestArg* src, unsigned int flags, const CbBase& cb)
    : HttpRequest<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo> >(5, url, bnet_CdpKeyRequest_GetEndpoint(src->a, src->b).c_str(), 0, cb, false)
{
    bnet_CdpUtil_AddCommonHeaders(this, url, flags);
    WideTemp header("Token ");
    const char* token = session->tokenData;
    if (session->tokenMarker == token) token = session->tokenInline;
    AppendValue(header, WideTemp(token));
    AppendKV((Container*)this, str_Authorization, &header);
}
}   // namespace ns_bnet_CdpKeyRequest_ctor

// @f4 0x14269d600
namespace ns_bnet_CdpKeyRequest_ApplyResponse {
// The SDK's free hook (StdAllocator::deallocate calls through it).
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

    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline const T* Fixed() const { return reinterpret_cast<const T*>(m_acFixed); }
    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    typedef _impl::FixedVector<unsigned int, 32, 1, _impl::StdAllocator<unsigned int> > UIntArray;

    // Reads the named array of numbers.
    __declspec(noalias) ErrorCode GetIntegerArray(const char* apName, UIntArray& arValues) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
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
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult : public UniquePtr<T> {
public:
    __declspec(noalias) explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult(T* apObject);
};

}  // namespace bnet

// A vector of bytes.  src: f4decomp_symbols.json (its _Reserve), std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> >
class uchar_bnet_impl_StdAllocator_uchar_Vector {
public:
    bool _Inside(const unsigned char* apValue) const { return apValue < _Mylast && _Myfirst <= apValue; }

    void push_back(const unsigned char& arValue)
    {
        if (_Inside(&arValue)) {
            size_t uiIndex = &arValue - _Myfirst;
            if (_Mylast == _Myend) {
                _Reserve(1);
            }
            Construct(_Mylast, _Myfirst[uiIndex]);
            ++_Mylast;
        } else {
            if (_Mylast == _Myend) {
                _Reserve(1);
            }
            Construct(_Mylast, arValue);
            ++_Mylast;
        }
    }

    void _Reserve(size_t auiCount);

    static void Construct(unsigned char* apSlot, const unsigned char& arValue)
    {
        if (apSlot) {
            *apSlot = arValue;
        }
    }
    // Appends a byte (push_back, the out-of-line instance).
    __declspec(noalias) void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(const unsigned char& arValue);

    unsigned char* _Myfirst;
    unsigned char* _Mylast;
    unsigned char* _Myend;
};

// Bytes with room for 32 inline; past that they move into the heap vector.
struct Unknown_Bytes {
    bool UsesFixed() const { return m_kVector._Myfirst == m_kVector._Mylast; }

    void push_back(const unsigned char& arValue)
    {
        if (!UsesFixed()) {
            m_kVector.push_back(arValue);
            m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
        } else {
            size_t uiCount = m_uiSize + 1;
            if (uiCount > 32) {
                bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(uiCount);
                m_kVector.push_back(arValue);
                m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
            } else {
                unsigned char* pSlot = m_acFixed + uiCount - 1;
                if (pSlot) {
                    *pSlot = arValue;
                }
                ++m_uiSize;
            }
        }
    }

    // push_back, where the heap move calls the vector's out-of-line push_back (as the game was compiled).
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back_(const unsigned char& arValue)
    {
        if (!UsesFixed()) {
            m_kVector.push_back(arValue);
            m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
        } else {
            size_t uiCount = m_uiSize + 1;
            if (uiCount > 32) {
                bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(uiCount);
                m_kVector.std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(arValue);
                m_uiSize = m_kVector._Mylast - m_kVector._Myfirst;
            } else {
                unsigned char* pSlot = m_acFixed + uiCount - 1;
                if (pSlot) {
                    *pSlot = arValue;
                }
                ++m_uiSize;
            }
        }
    }

    // Moves the inline bytes into the heap vector, with room for the count.
    void bnet_impl_FixedVector_CopyStaticToDynamic_uchar_32(size_t auiCount);

    uchar_bnet_impl_StdAllocator_uchar_Vector m_kVector;    // 00
    size_t m_uiSize;                                        // 18
    unsigned char m_acFixed[0x20];                          // 20
};

// The extra info of a reply: two byte strings.
struct Unknown_ExInfo {
    Unknown_Bytes kInfoA;   // 00
    Unknown_Bytes kInfoB;   // 40
};

// A new extra info (allocated and built out of line).
Unknown_ExInfo* bnet_impl_Memory_New_bnet_CdpKeyResult();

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
    Unknown_Optional<bnet::UniquePtr<Unknown_ExInfo> > kData;   // 10
    uint64_t uiResult;                                                          // 28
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

// The bnet result of an HTTP status.  src: f4decomp_symbols.json
uint64_t HttpStatusToResult(int aiStatus, int aiError, int aiKind);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpKeyResult(Unknown_Callback** appCallback);

// The "not one element" message, "ex_info_A" and "ex_info_B" with their "not found" messages.
extern const char str_No_depot_or_more_than_one_depots_found_f[];
extern const char str_ex_info_A[];
extern const char str_ex_info_A_not_found_in_Json[];
extern const char str_ex_info_B[];
extern const char str_ex_info_B_not_found_in_Json[];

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

    // Handles the extra info reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_CdpKeyRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the extra info reply: reports HTTP errors, reads the two number arrays as bytes into a new extra info
// and hands it over.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_CdpKeyRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = HttpStatusToResult(iStatus, apResp->bnet_HttpResponse_GetCode(), 2);
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    if (apResp->bnet_HttpResponse_GetData()->m_uiChildCount != 1) {
        SetError(str_No_depot_or_more_than_one_depots_found_f);
        return MakeResult(0x0017000000000004ull);
    }
    bnet::ElementNode::UIntArray kInfoA;
    if (apResp->bnet_HttpResponse_GetData()->m_pChildren->GetIntegerArray(str_ex_info_A, kInfoA) != bnet::ElementNode::kOK) {
        SetError(str_ex_info_A_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult<Unknown_ExInfo> spInfo(bnet_impl_Memory_New_bnet_CdpKeyResult());
    for (const unsigned int* pValue = kInfoA.begin(), * pEnd = kInfoA.end(); pValue != pEnd; ++pValue) {
        unsigned char cValue = static_cast<unsigned char>(*pValue);
        spInfo.m_pObject->kInfoA.std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back_(cValue);
    }
    bnet::ElementNode::UIntArray kInfoB;
    if (apResp->bnet_HttpResponse_GetData()->m_pChildren->GetIntegerArray(str_ex_info_B, kInfoB) != bnet::ElementNode::kOK) {
        SetError(str_ex_info_B_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    for (const unsigned int* pValue = kInfoB.begin(), * pEnd = kInfoB.end(); pValue != pEnd; ++pValue) {
        unsigned char cValue = static_cast<unsigned char>(*pValue);
        spInfo.m_pObject->kInfoB.push_back(cValue);
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->kData = static_cast<bnet::UniquePtr<Unknown_ExInfo>&&>(spInfo);
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpKeyResult(&m_pCallback);
}
}   // namespace ns_bnet_CdpKeyRequest_ApplyResponse
