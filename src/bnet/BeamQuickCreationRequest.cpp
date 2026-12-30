// Functions of bnet/BeamQuickCreationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "shared/BNetHttpResponse.h"

// @f4 0x1426c1b50
namespace ns_bnet_BeamQuickCreationRequest_ctor {
// src: reasoned from the request descriptor and callback arguments.
extern const void* bnet_ENDPOINT_11;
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
class BeamUserData;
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
class FixedString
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
    void Append(const FixedString<1800>& value);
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

    FixedString<1800> text;
};
}

// src: AccountQuickCreationInfo symbols and serialized field names.
class AccountQuickCreationInfo
{
public:
    _impl::FixedString<96> email;
    int country;
    int language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    _impl::FixedString<64> username;
    _impl::LegalDocumentIds legalDocuments;
    bool verifyEmailFirst;
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamUserCallback;

// src: RTTI.
class BeamQuickCreationRequest : public HttpRequest<BeamUserCallback>
{
public:
    BeamQuickCreationRequest(GlobalInfo& context, const AccountQuickCreationInfo& account,
                             Platform platform, const CbBase& callback);
    ~BeamQuickCreationRequest();

private:
    _impl::JsonBuilder json;
};
}

void bnet_BaseHttpRequest_AddBNETorBEAMKey(bnet::BeamQuickCreationRequest* request);
void bnet_BaseHttpRequest_AddFingerprint(bnet::BeamQuickCreationRequest* request);
void bnet_BaseHttpRequest_AddContentType(bnet::BeamQuickCreationRequest* request, const char* contentType);
void bnet_BaseHttpRequest_AddBEAMPlatform(bnet::BeamQuickCreationRequest* request);
void bnet_impl_JsonBuilder_AddKeyValue_char(bnet::_impl::JsonBuilder* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_AddKeyValue_bool(bnet::_impl::JsonBuilder* writer, const char* key, bool value);
void bnet_impl_JsonBuilder_ArrayBegin_char(bnet::_impl::JsonBuilder* writer, const char* key);
void bnet_impl_JsonBuilder_ArrayEnd(bnet::_impl::JsonBuilder* writer);
void bnet_impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* writer, const char* key);
bnet::_impl::JsonValueText bnet_impl_detail_ToValue_ctor_bool(bool value);
void bnet_impl_detail_FixedString_Append_4096_uint64(bnet::_impl::JsonBuilder* writer, const char* text, size_t length);
void bnet_impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* writer);

// src: fixed string diagnostic and JSON text append.
inline void bnet::_impl::JsonBuilder::Append(const FixedString<1800>& value)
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
BeamQuickCreationRequest::BeamQuickCreationRequest(GlobalInfo& context,
                                                 const AccountQuickCreationInfo& account,
                                                 Platform, const CbBase& callback)
    : HttpRequest<BeamUserCallback>(1, &context, bnet_ENDPOINT_11, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
    bnet_BaseHttpRequest_AddBEAMPlatform(this);

    _impl::JsonBuilder& writer = json;
    writer.BeginObject();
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
}   // namespace ns_bnet_BeamQuickCreationRequest_ctor

// @f4 0x1426c20b0
namespace ns_bnet_BeamQuickCreationRequest_ApplyResponse {
struct BNetResponseData;
struct BNetErrorBuf;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    T* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetScopedData {
    void* ptr;
    void (*deleter)(void*);

    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData data;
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
void bnet_HttpRequest_SetResponseInfo_BeamUserData(BNetHandler* self, BNetHttpResponse* resp);
uint32_t bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* bnet_HttpResponse_GetData(BNetHttpResponse* resp);
void bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamUserData(void* out, void** src) throw(...);
}

extern BNetScopedData bnet_UserConverter_CreateBeamUserData(void* json, uint32_t sub, uint64_t* errCode, BNetErrorBuf* errBuf) throw(...);

template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_BeamUserData(this, (void**)&other);
}

// Parses a BNet JSON response payload, stores it in the result holder, and logs any parse error.
// src: reasoned name
BNetResultPtr BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_BeamUserData(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    uint64_t parseErr = 0;
    BNetErrorBuf errBuf;
    errBuf.f8 = 0;
    errBuf.msg[0] = 0;
    uint32_t sub2 = bnet_HttpResponse_GetCode(resp);
    BNetScopedData holder = bnet_UserConverter_CreateBeamUserData(bnet_HttpResponse_GetData(resp), sub2, &parseErr, &errBuf);

    this->result->statusCode = errCode;
    BNetResponseData* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    void* tmpPtr = res->data.ptr;
    res->data.ptr = holder.ptr;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;

    if (parseErr != 0) {
        this->LogError(errBuf.msg);
        return this->MakeError(parseErr);
    }
    return *reinterpret_cast<BNetResultPtr*>(&this->result);
}
}   // namespace ns_bnet_BeamQuickCreationRequest_ApplyResponse
