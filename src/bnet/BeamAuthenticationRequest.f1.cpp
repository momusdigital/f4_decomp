// Functions of bnet/BeamAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1426de100
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// An owned object of any type and its deleter.  src: f4decomp_symbols.json (HandlePair)
struct Handle {
    typedef void (*Deleter)(void*);

    Handle() : pObject(0), pDeleter(0) {}
    // Takes over the other's object (an auto_ptr-style copy).
    Handle(Handle& arOther) : pObject(arOther.pObject), pDeleter(arOther.pDeleter)
    {
        arOther.pObject = 0;
        arOther.pDeleter = 0;
    }
    void* pObject;
    Deleter pDeleter;
};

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
        clear();
        _Tidy();
    }

    bool UsesFixed() const { return m_pFirst == m_pLast; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void _Tidy()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
            m_pFirst = 0;
            m_pLast = 0;
            m_pEnd = 0;
        }
    }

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
    TextBuffer() : m_uiSize(0) { m_acBuffer[0] = 0; }

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr : public Handle {
public:
    UniquePtr() {}
    ~UniquePtr()
    {
        if (pDeleter) {
            pDeleter(pObject);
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
        Deleter pOldDeleter = pDeleter;
        pDeleter = arOther.pDeleter;
        arOther.pDeleter = pOldDeleter;
        void* pOldObject = pObject;
        pObject = arOther.pObject;
        arOther.pObject = pOldObject;
    }

    void reset()
    {
        if (pDeleter) {
            pDeleter(pObject);
        }
        pObject = 0;
    }
};
class BaseCallback;

template <>
class UniquePtr<BaseCallback> {
public:
    void* m_pObject;
    void* m_pDeleter;

    ~UniquePtr();
};


}  // namespace bnet

// Two owned objects.  src: f4decomp_symbols.json
struct HandlePair {
    HandlePair(Handle aFirst, Handle aSecond);

    Handle kFirst;
    Handle kSecond;
};

// The legal documents of a reply.
struct Unknown_Documents;
// The signed-in account of a reply.
struct Unknown_Account;

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > Unknown_Nodes;
typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;

// Reads the legal documents.
bnet::UniquePtr<Unknown_Documents> bnet_LegalConverter_CreateLegalDocs(const Unknown_Nodes& arNodes, uint64_t* apError,
    Unknown_ErrorText* apErrorText);
// Reads a sign-in reply: the access token and the account.
bnet::UniquePtr<Unknown_Account> bnet_UserConverter_CreateBeamUserData(const bnet::ElementNode* apRoot, int aiKind, uint64_t* apError,
    Unknown_ErrorText* apErrorText);

// Where a request's reply goes: the parsed data and the result.
struct Unknown_Callback {
    void SetData(bnet::UniquePtr<HandlePair>&& arData)
    {
        bHasData = true;
        spData = static_cast<bnet::UniquePtr<HandlePair>&&>(arData);
    }

    char acHeader[0x10];
    bool bHasData;                                  // 10
    bnet::UniquePtr<HandlePair> spData;   // 18
    uint64_t uiResult;                              // 28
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

// Wraps a new pair in a unique pointer.
bnet::UniquePtr<HandlePair> bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(HandlePair* apPair);
// The bnet result of an HTTP status.
uint64_t bnet_StatusCodeToUslError(int aiStatus, int aiError);
// The result of a finished request.
bnet::UniquePtr<bnet::BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(Unknown_Callback** appCallback);

// "legal_documents".
extern const char str_legal_documents[];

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

    // Handles the sign-in reply.
    bnet::UniquePtr<bnet::BaseCallback> bnet_BeamAuthenticationRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the sign-in reply: reports HTTP errors, reads the optional legal documents and the account, and hands
// both over.  src: reasoned from the code (bnet SDK request handler)
bnet::UniquePtr<bnet::BaseCallback> ReqHandler::bnet_BeamAuthenticationRequest_ApplyResponse(HttpResp* apResp)
{
    OnHttpError(apResp);
    int iStatus = apResp->iStatus;
    uint64_t uiResult = bnet_StatusCodeToUslError(iStatus, apResp->bnet_HttpResponse_GetCode());
    if (apResp->bnet_HttpResponse_HasError()) {
        return MakeResult(uiResult);
    }
    bnet::UniquePtr<Unknown_Documents> spDocuments;
    Unknown_Nodes kNodes;
    Unknown_ErrorText kDocumentsError;
    if (apResp->bnet_HttpResponse_GetData()->GetElementNodeArray(str_legal_documents, kNodes) == bnet::ElementNode::kOK) {
        uint64_t uiError = 0;
        spDocuments = bnet_LegalConverter_CreateLegalDocs(kNodes, &uiError, &kDocumentsError);
        if (uiError != 0) {
            SetError(kDocumentsError.m_acBuffer);
            return MakeResult(uiError);
        }
    }
    bnet::UniquePtr<Unknown_Account> spAccount;
    Unknown_ErrorText kAccountError;
    {
        uint64_t uiError;
        spAccount = bnet_UserConverter_CreateBeamUserData(apResp->bnet_HttpResponse_GetData(), apResp->bnet_HttpResponse_GetCode(), &uiError, &kAccountError);
        if (uiError != 0) {
            SetError(kAccountError.m_acBuffer);
            return MakeResult(uiError);
        }
    }
    m_pCallback->SetData(bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(
        new (bnet_impl_Memory_s_allocator(sizeof(HandlePair))) HandlePair(
            spAccount, spDocuments)));
    m_pCallback->uiResult = uiResult;
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamAuthResult(&m_pCallback);
}
