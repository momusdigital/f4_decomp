// Functions of bnet/UgcCreationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include "shared/CbBase.h"

// @f4 0x14262bf40
namespace ns_bnet_UgcCreationRequest_ctor {
extern const void *bnet_UgcCreationRequest_ENDPOINT;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[], str_Endpoint_recommends_at_least_one_platfor[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int logLevel, char const *format, ...);
extern char const *bnet_PlatformEnumToString(int platform);
extern int bnet_GetCurrentPlatform();
extern void bnet_Logger_Log_bnet_UgcLogT(int severity, const char *format, ...);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *text);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U> &) {}
    T *allocate(size_t count);
    void deallocate(T *p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
};

template<unsigned N, bool Grow = true, bool Warn = true> class FixedString {
public:
    std::vector<char, StdAllocator<char> > m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    bool hasHeapStorage() const { return m_dynamicBuffer.capacity() > 0; }
    const char *data() const { return hasHeapStorage() ? m_dynamicBuffer.data() : m_buffer; }
};

template<class T, unsigned N> class FixedVector : private std::vector<T, StdAllocator<T> > {
    typedef std::vector<T, StdAllocator<T> > Base;
public:
    size_t m_size;
    unsigned char m_buffer[sizeof(T) * N];
    const T *buffer() const { return reinterpret_cast<const T *>(m_buffer); }
    const T *begin() const { return !Base::empty() ? Base::data() : buffer(); }
    const T *end() const { return !Base::empty() ? Base::data() + m_size : buffer() + m_size; }
};
}

template<class T, bool Copyable = true> struct Optional {
    T m_data;
    bool m_hasData;
};

using _impl::FixedString;
using _impl::FixedVector;
enum Platform { Android, XboxOne, PlayStation4, Windows, IOS, Linux, BNet, NintendoNetwork };
class UgcCreationInfo {
public:
    FixedString<128> m_title;
    FixedString<512, true, false> m_description;
    bool m_notesSet;
    FixedString<256> m_notes;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_langSet;
    FixedString<50> m_lang;
    bool m_productNameSet;
    FixedString<128> m_productName;
    FixedVector<Platform, 10> m_platforms;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    FixedVector<FixedString<32>, 16> m_requiredDlcs;
    Optional<bool> m_wip, m_cc_isCreationClubContent, m_isBundle;
    FixedString<96> m_cc_authorEmail;
};

namespace _impl {
namespace _detail {
class ToValue {
    FixedString<1800, true, false> m_str;
public:
    explicit ToValue(char *text);
    const char *data() const { return m_str.data(); }
};
}
class JsonBuilder {
    FixedString<4096> m_json;
    enum Mode { Object, Array };
    struct LevelData { Mode mode; bool needSeparator; };
    FixedVector<LevelData, 6> m_editionStack;
public:
    void AddSeparator();
};
}
}

using bnet::_impl::JsonBuilder;
using bnet::_impl::_detail::ToValue;

// Boolean conversion constructs a temporary in the caller and returns its address.
extern ToValue bnet_impl_detail_ToValue_ctor_bool(bool value);
extern void bnet_impl_JsonBuilder_AddKeyValue_char(JsonBuilder *json, const char *key, const char *value);
extern void bnet_impl_JsonBuilder_ArrayBegin_char(JsonBuilder *json, const char *key);
extern void bnet_impl_JsonBuilder_Push_char(JsonBuilder *json, const char *value);
extern void bnet_impl_JsonBuilder_ArrayEnd(JsonBuilder *json);
extern void bnet_impl_detail_FixedString_Append_4096_uint64(JsonBuilder *json, const char *value, size_t size);
extern void bnet_impl_JsonBuilder_AddKey(JsonBuilder *json, const char *key);
extern void bnet_impl_JsonBuilder_ObjectEnd(JsonBuilder *json);

inline bool LogWarnings() {
    return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0;
}

class JsonWriter : public JsonBuilder {
public:
    void BeginObject();
    void Append(const char *text) {
        if (!text) {
            if (LogWarnings())
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
            return;
        }
        bnet_impl_detail_FixedString_Append_4096_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }

    void Write(const char *value) {
        AddSeparator();
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, const char *value) {
        AddSeparator();
        bnet_impl_JsonBuilder_AddKey(this, key);
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, bool value) {
        AddSeparator();
        bnet_impl_JsonBuilder_AddKey(this, key);
        Append(bnet_impl_detail_ToValue_ctor_bool(value).data());
    }
};

extern void bnet_BaseHttpRequest_AddBNETKey(void *request);
extern void bnet_BaseHttpRequest_AddFingerprint(void *request);
extern void bnet_BaseHttpRequest_AddUserToken_User_bool(void *request, const void *auth, bool enabled);
extern void bnet_BaseHttpRequest_AddContentType(void *request, const char *contentType);

namespace bnet {
class User;
class GlobalInfo;
class UgcCreationResult;
class HttpResponseInfo;
template<class T> class UniquePtr;
template<class T, class Info> class Callback : public CbBase {};
typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> CreationCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> > CreationRequest;

class UgcCreationRequest : public CreationRequest {
public:
    UgcCreationRequest(const User &user, const GlobalInfo &context, const UgcCreationInfo &info,
                       const CreationCallback &callback);
    virtual ~UgcCreationRequest();
};

inline const char *PlatformName(Platform platform) {
    switch (platform) {
    case Android: return "ANDROID";
    case XboxOne: return "XB1";
    case PlayStation4: return "PS4";
    case Windows: return "WINDOWS";
    case IOS: return "iOS";
    case Linux: return "LINUX";
    case BNet: return "BNET";
    case NintendoNetwork: return "NINTENDONETWORK";
    default: return "";
    }
}

// src: PDB 1.10.155
UgcCreationRequest::UgcCreationRequest(const User &user, const GlobalInfo &context,
                                       const UgcCreationInfo &info, const CreationCallback &callback)
    : CreationRequest(6, &context, bnet_UgcCreationRequest_ENDPOINT, 1, callback, false) {
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, &user, true);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    json.BeginObject();
    bnet_impl_JsonBuilder_AddKeyValue_char(&json, "title", info.m_title.data());
    bnet_impl_JsonBuilder_AddKeyValue_char(&json, "description", info.m_description.data());
    if (info.m_notesSet)
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "notes", info.m_notes.data());
    if (info.m_langSet)
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "lang", info.m_lang.data());
    if (info.m_productNameSet)
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "product_name", info.m_productName.data());
    if (info.m_categories.m_size) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "categories");
        for (const auto &category : info.m_categories)
            bnet_impl_JsonBuilder_Push_char(&json, category.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_platforms.m_size) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "platforms");
        for (Platform platform : info.m_platforms)
            json.Write(PlatformName(platform));
    } else {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "platforms");
        bnet_impl_JsonBuilder_Push_char(&json, bnet_PlatformEnumToString(bnet_GetCurrentPlatform()));
        if (LogWarnings())
            bnet_Logger_Log_bnet_UgcLogT(4, str_Endpoint_recommends_at_least_one_platfor);
    }
    bnet_impl_JsonBuilder_ArrayEnd(&json);
    if (info.m_requiredMods.m_size) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_requiredDlcs.m_size) {
        bnet_impl_JsonBuilder_ArrayBegin_char(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlcs)
            json.Write(dlc.data());
        bnet_impl_JsonBuilder_ArrayEnd(&json);
    }
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    if (info.m_cc_isCreationClubContent.m_hasData) {
        const bool isCreation = info.m_cc_isCreationClubContent.m_data;
        json.Write("cc_mod", isCreation);
        if (isCreation && info.m_cc_authorEmail.m_length > 0)
            json.Write("author_email", info.m_cc_authorEmail.data());
    } else {
        json.Write("cc_mod", false);
    }
    if (info.m_isBundle.m_hasData)
        json.Write("bundle", info.m_isBundle.m_data);
    bnet_impl_JsonBuilder_ObjectEnd(&json);
}
}
}   // namespace ns_bnet_UgcCreationRequest_ctor

// @f4 0x14262cd30
namespace ns_bnet_UgcCreationRequest_ApplyResponse {
// The SDK's allocation and free hooks (StdAllocator calls through them).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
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

typedef _impl::_detail::FixedString<char, 10, 1, 1, _impl::StdAllocator<char> > DocumentId;
// A profile string: a string with room for 0x40 characters, freed by the profile.
struct ProfileString {
    ProfileString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x40];
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Unescapes the text.
    DocumentId bnet_JsonSubString_str_10_1() const;

    const char* pText;
    size_t uiLength;
};

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element.
    ErrorCode GetNode(const char* apName, const ElementNode** appChild) const;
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

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

struct UserProfile;

}  // namespace bnet

// Frees the profile's strings (UserProfile's destructor).
void bnet_Ugc_CreationClubAuthorData_dtor(bnet::UserProfile* apProfile);

namespace bnet {

// A user's profile.  src: layout from the code
struct UserProfile {
    ~UserProfile() throw() { bnet_Ugc_CreationClubAuthorData_dtor(this); }

    ProfileString kFirstName;   // 000
    ProfileString kLastName;    // 060
    ProfileString kUsername;    // 0c0
    int iCountry;               // 120
};

}  // namespace bnet

// A copy of a profile (the SDK's out-of-line copy constructor).
struct Unknown_ProfileCopy_bnet_Ugc_CreationClubAuthorData_ctor : bnet::UserProfile {
    Unknown_ProfileCopy_bnet_Ugc_CreationClubAuthorData_ctor(const bnet::UserProfile& arOther);
};

// A value that may be unset.
template <class T>
struct Unknown_Optional {
    explicit Unknown_Optional(const T& arValue) : bSet(true)
    {
        void* pStorage = auiStorage;
        new (pStorage) Unknown_ProfileCopy_bnet_Ugc_CreationClubAuthorData_ctor(arValue);
    }

    uint64_t auiStorage[sizeof(T) / 8];     // 000
    bool bSet;                              // 128
};

typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;

// Reads a user profile: names, username and country.
void bnet_UgcConverter_ConvertCreationClubAuthorData(const bnet::ElementNode* apRoot, bnet::UserProfile* apProfile, bnet::BNetError* apError,
    Unknown_ErrorText* apErrorText);

// The reply's data: the entitlement, the document and its author.
struct Unknown_Reply {
    Unknown_Reply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
        : iEntitlement(aiEntitlement), kDocument(static_cast<bnet::DocumentId&&>(arDocument)), kAuthor(arAuthor) {}

    int iEntitlement;                                       // 000
    bnet::DocumentId kDocument;                             // 008
    Unknown_Optional<bnet::UserProfile> kAuthor;    // 038
};

// Makes the reply's data on the SDK's heap.
__forceinline Unknown_Reply* NewReply(const int& aiEntitlement, bnet::DocumentId&& arDocument, const bnet::UserProfile& arAuthor)
{
    return new (bnet_impl_Memory_s_allocator(sizeof(Unknown_Reply)))
        Unknown_Reply(aiEntitlement, static_cast<bnet::DocumentId&&>(arDocument), arAuthor);
}

// Hands the reply's data to its owner with the SDK's deleter.
bnet::UniquePtr<Unknown_Reply> bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult(Unknown_Reply* apReply);

// Where a request's reply goes.
struct Unknown_Callback {
    // Stores the reply's data.
    void bnet_Callback_SetData_UgcCreationResult(bnet::UniquePtr<Unknown_Reply>&& arReply);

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
Unknown_Result bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcCreationResult(Unknown_Callback** appCallback);

// The reply's element names and their "not found" messages.
extern const char str_platform_response[];
extern const char str_platform_response_not_found_in_Json[];
extern const char str_entitlement_id[];
extern const char str_entitlement_id_not_found_in_Json[];
extern const char str_document_id[];
extern const char str_document_id_not_found_in_Json[];
extern const char str_author[];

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

    // Handles the entitlement reply.
    Unknown_Result bnet_UgcCreationRequest_ApplyResponse(HttpResp* apResp);

    char acData[0x22640];
    Unknown_Callback* m_pCallback;      // 22648
};

// Handles the entitlement reply: reports HTTP errors, reads the entitlement, the document and its optional author
// and hands them over.
// src: reasoned from the code (bnet SDK request handler)
Unknown_Result ReqHandler::bnet_UgcCreationRequest_ApplyResponse(HttpResp* apResp)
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
    int iEntitlement;
    if (pResponse->GetInteger(str_entitlement_id, &iEntitlement) != bnet::ElementNode::kOK) {
        SetError(str_entitlement_id_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::StringRef kDocument;
    if (pResponse->GetString(str_document_id, &kDocument) != bnet::ElementNode::kOK) {
        SetError(str_document_id_not_found_in_Json);
        return MakeResult(0x0002000000000005ull);
    }
    bnet::UserProfile kAuthor;
    {
        const bnet::ElementNode* pAuthor;
        if (pResponse->GetNode(str_author, &pAuthor) == bnet::ElementNode::kOK) {
            bnet::BNetError eError;
            Unknown_ErrorText kErrorText;
            bnet_UgcConverter_ConvertCreationClubAuthorData(pAuthor, &kAuthor, &eError, &kErrorText);
            if (eError != bnet::BNET_OK) {
                SetError(kErrorText.m_acBuffer);
                return MakeResult(eError);
            }
        }
    }
    m_pCallback->uiResult = uiResult;
    m_pCallback->bnet_Callback_SetData_UgcCreationResult(bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult(NewReply(iEntitlement, kDocument.bnet_JsonSubString_str_10_1(), kAuthor)));
    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_UgcCreationResult(&m_pCallback);
}
}   // namespace ns_bnet_UgcCreationRequest_ApplyResponse
