// Functions of bnet/AccountUpgradeAnonymousToQuickRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <new>
#include "shared/BNetHttpResponse.h"

// @f4 0x142667b20
// src: reasoned from the request descriptor and callback arguments.
extern const void* bnet_ENDPOINT_10;
struct CbBase;

extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_application_json[]; // src: "application/json"
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// src: reasoned from the code remapping before language serialization.
int RemapCodes8And11(int language);
const char* bnet_CountryEnumToString(int country);
const char* bnet_LanguageEnumToString(int language);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

// src: reasoned from the call for each document ID.
void BnetFetchById(void* writer, unsigned int documentId);

// src: known JsonWriter symbol.
class JsonWriter
{
public:
    void BeginObject();
};

namespace bnet
{
namespace _impl
{
template <class T> class StdAllocator;
template <size_t Capacity, int A, int B, class Allocator> class FixedString;
}
class HttpResponseInfo;
struct GlobalInfo;
enum Platform { kPlatformUnknown };
template <class T> class UniquePtr;
template <class Result, class Response> class Callback;

// src: RTTI.
template <class CallbackType>
class HttpRequest
{
public:
    HttpRequest(unsigned int method, const void* context, const void* route,
                unsigned int flags, const CbBase& callback, bool deferred);
    virtual ~HttpRequest();

private:
    // src: request state owned by the base constructor and destructor.
    std::aligned_storage<0x215d0, 8>::type requestState;
};

// src: Logger::Log symbol and the fixed string diagnostic.
enum LoggerSeverity { kWarning = 4 };
class BdkMemoryLogT;
class Logger
{
public:
    template <class LogType>
    static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl
{
// src: inline storage fallback and the fixed string diagnostic.
template <size_t Capacity>
class InlineString
{
public:
    const char* c_str() const
    {
        const char* text = first;
        if (capacityEnd == text)
            text = buffer;
        return text;
    }

    char* first;
    char* last;
    char* capacityEnd;
    size_t length;
    char buffer[Capacity];
};

// src: inline document ID storage and vector iteration.
class LegalDocumentIds
{
public:
    const unsigned int* begin() const
    {
        return heapBegin != heapEnd ? heapBegin : buffer;
    }

    const unsigned int* end() const
    {
        if (heapBegin != heapEnd)
            return heapBegin + size;
        return buffer + size;
    }

    unsigned int* heapBegin;
    unsigned int* heapEnd;
    unsigned int* capacityEnd;
    size_t size;
    unsigned int buffer[16];
};

// src: JsonBuilder::AddSeparator symbol.
class JsonBuilder : public JsonWriter
{
public:
    void AddSeparator();
    void Append(const InlineString<1800>& value);
};

// src: boolean serialization and ownership of its temporary string buffer.
class JsonValueText
{
public:
    ~JsonValueText()
    {
        if (text.first)
            bnet_impl_detail_ToValue_ctor_helper(text.first);
    }

    InlineString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::InlineString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::InlineString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<_impl::FixedString<2000, 1, 1, _impl::StdAllocator<char> >, HttpResponseInfo> UpgradeCallback;

// src: RTTI.
class AccountUpgradeAnonymousToQuickRequest : public HttpRequest<UpgradeCallback>
{
public:
    AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context, const void* session,
                                          const AccountQuickCreationInfo& account,
                                          const CbBase& callback);
    ~AccountUpgradeAnonymousToQuickRequest();

private:
    _impl::JsonBuilder json;
};
}

void bnet_BaseHttpRequest_AddFingerprint(bnet::AccountUpgradeAnonymousToQuickRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::AccountUpgradeAnonymousToQuickRequest* request, const char* contentType);
void bnet_BaseHttpRequest_AddPlatform(bnet::AccountUpgradeAnonymousToQuickRequest* request);
const char* bnet_User_GetSessionId(const void* session);   // the session token text
void bnet_impl_JsonBuilder_AddKeyValue_char(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_AddKeyValue_bool(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void bnet_impl_JsonBuilder_ArrayBegin_char(bnet::_impl::JsonBuilder* writer, const char* key);
void bnet_impl_JsonBuilder_ArrayEnd(bnet::_impl::JsonBuilder* writer);
void bnet_impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText bnet_impl_detail_ToValue_ctor_bool(bool value);
void bnet_impl_detail_FixedString_Append_4096_uint64(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void bnet_impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const InlineString<1800>& value)
{
    const char* text = value.c_str();
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kWarning && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kWarning, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
    else
    {
        bnet_impl_detail_FixedString_Append_4096_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
}

namespace bnet
{
// src: RTTI vtable name; 0x142667b20, the anonymous-to-quick upgrade sibling of BeamQuickCreationRequest
AccountUpgradeAnonymousToQuickRequest::AccountUpgradeAnonymousToQuickRequest(GlobalInfo& context,
                                                 const void* session,
                                                 const AccountQuickCreationInfo& account,
                                                 const CbBase& callback)
    : HttpRequest<UpgradeCallback>(2, &context, bnet_ENDPOINT_10, 1, callback, false)
{
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
    bnet_BaseHttpRequest_AddPlatform(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "session_token", bnet_User_GetSessionId(session));
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "email_address", account.email.c_str());
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "country", bnet_CountryEnumToString(account.country));
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "language", bnet_LanguageEnumToString(RemapCodes8And11(account.language)));
    bnet_impl_JsonBuilder_AddKeyValue_bool(&writer, "coppa_compliant", account.coppaCompliant);
    bnet_impl_JsonBuilder_AddKeyValue_bool(&writer, "news_offers_opt_in", account.newsOffersOptIn);

    if (account.username.length > 0)
        bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "username", account.username.c_str());

    if (account.legalDocuments.size != 0)
    {
        bnet_impl_JsonBuilder_ArrayBegin_char(&writer, "legal_document_ids");
        const unsigned int* document = account.legalDocuments.begin();
        const unsigned int* end = account.legalDocuments.end();
        for (; document != end; ++document)
            BnetFetchById(&writer, *document);
        bnet_impl_JsonBuilder_ArrayEnd(&writer);
    }

    const bool verifyEmailFirst = account.verifyEmailFirst;
    writer.AddSeparator();
    bnet_impl_JsonBuilder_AddKey(&writer, "verify_email_first");
    writer.Append(bnet_impl_detail_ToValue_ctor_bool(verifyEmailFirst).text);
    bnet_impl_JsonBuilder_ObjectEnd(&writer);
}
}

// @f4 0x1426681b0
struct BNetResponseData;

struct BNetResultPtr {
    void* ptr;
    void* pad;
    BNetResultPtr(const BNetResultPtr& other);
    ~BNetResultPtr();
};

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
}

struct BNetParsed {
    void* ptr;
    uint8_t pad08[2024];
    ~BNetParsed() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct BNetJsonVal {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal() : f0(0), f8(0) {}
    BNetParsed bnet_JsonSubString_str_2000_1() throw(...);
};

struct BNetResponseData {
    uint8_t pad0[2056];
    uint64_t statusCode;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual BNetResultPtr MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    BNetResultPtr HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
void bnet_HttpRequest_SetResponseInfo_FixedString_2000(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal* outVal);
void bnet_Callback_SetData_FixedString_2000(BNetResponseData* dst, const BNetParsed& src) throw(...);
void bnet_impl_UniquePtrFactory_StaticCast_FixedString_2000(BNetResultPtr* out, BNetResponseData** src) throw(...);
}

inline BNetResultPtr::BNetResultPtr(const BNetResultPtr& other) {
    bnet_impl_UniquePtrFactory_StaticCast_FixedString_2000(this, (BNetResponseData**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_FixedString_2000(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonVal val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "platform.response", &val) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    this->result->statusCode = errCode;
    bnet_Callback_SetData_FixedString_2000(this->result, val.bnet_JsonSubString_str_2000_1());
    return *reinterpret_cast<BNetResultPtr*>(&this->result);
}
