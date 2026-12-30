// Functions of bnet/SessionQuickCreateRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/CbBase.h"

// @f4 0x1426c2910

class JsonWriter {
public:
    void BeginObject();
    void EndObject();
};

int RemapCodes8And11(int code);
void BnetFetchById(void* writer, unsigned int id);

extern void (*bnet_impl_detail_ToValue_ctor_helper)(const char*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

struct BnetString {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x10];

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetFixedString {
    const char* data;
    uint64_t unk08;
    const char* marker;
    uint64_t length;
    char inlineData[0x710];

    ~BnetFixedString() {
        const char* p = data;
        if (p != 0) {
            bnet_impl_detail_ToValue_ctor_helper(p);
        }
    }

    const char* c_str() const {
        const char* v = data;
        if (marker == v) {
            return inlineData;
        }
        return v;
    }
};

struct BnetIdVector {
    const uint32_t* data;
    const uint32_t* marker;
    uint64_t unk10;
    uint64_t count;
    uint32_t inlineData[0x10];

    const uint32_t* begin() const {
        if (data != marker) {
            return data;
        }
        return inlineData;
    }

    const uint32_t* end() const {
        if (data != marker) {
            return data + count;
        }
        return inlineData + count;
    }
};

struct BnetQuickCreateData {
    BnetString emailAddress;
    uint8_t unk30[0x50];
    uint32_t country;
    uint32_t language;
    bool newsOffersOptIn;
    bool coppaCompliant;
    uint8_t unk8a[6];
    BnetString username;
    uint8_t unkc0[0x30];
    BnetIdVector legalDocumentIds;
    bool verifyEmailFirst;
};

struct BnetClient {
    uint8_t unk00[0x1f8];
    char clientId[0x40];
};

void bnet_impl_JsonBuilder_AddKeyValue_char(void* writer, const char* key, const char* value);
const char* bnet_CountryEnumToString(uint32_t code);
const char* bnet_LanguageEnumToString(int code);
void bnet_impl_JsonBuilder_AddKeyValue_bool(void* writer, const char* key, bool value);
BnetClient* bnet_GlobalInfo_GetProduct(const void* client);
void bnet_impl_JsonBuilder_ArrayBegin_char(void* writer, const char* key);
void bnet_impl_JsonBuilder_ArrayEnd(void* writer);
void bnet_impl_JsonBuilder_AddKey(void* writer, const char* key);
BnetFixedString bnet_impl_detail_ToValue_ctor_bool(bool value);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_4096_uint64(void* writer, const char* value, size_t length);
void bnet_impl_JsonBuilder_ObjectEnd(void* writer);
void bnet_BaseHttpRequest_AddBEAMKey(void* self);
void bnet_BaseHttpRequest_AddBEAMPlatform(void* self);

namespace bnet {

enum LoggerSeverity {
    LS_Error = 4
};

class BdkMemoryLogT {};

class Logger {
public:
    template <class Tag>
    static void Log(LoggerSeverity sev, const char* fmt, ...);
};

} // namespace bnet

__forceinline void WriteFixedStr(JsonWriter* w, const BnetFixedString& s) {
    const char* text = s.c_str();
    if (text == 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LS_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    } else {
        bnet_impl_detail_FixedString_Append_4096_uint64(w, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
}

namespace bnet {

namespace _impl {
class JsonBuilder {
public:
    void AddSeparator();
};
}

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* client, const void* url, const CbBase& cb);
    virtual ~SessionTokenRequest();
};

class SessionQuickCreateRequest : public SessionTokenRequest {
public:
    SessionQuickCreateRequest(
        const void* client,
        const BnetQuickCreateData* data,
        const void* unused,
        const CbBase& cb);

    uint8_t unk08[0x215d0];
    JsonWriter writer;
};

} // namespace bnet

bnet::SessionQuickCreateRequest::SessionQuickCreateRequest(
    const void* client,
    const BnetQuickCreateData* data,
    const void* unused,
    const CbBase& cb)
    : SessionTokenRequest(client, "/create-quick-account", cb)
{
    (void)unused;
    bnet_BaseHttpRequest_AddBEAMKey(this);
    bnet_BaseHttpRequest_AddBEAMPlatform(this);

    JsonWriter* w = &writer;
    w->BeginObject();

    bnet_impl_JsonBuilder_AddKeyValue_char(w, "email_address", data->emailAddress.c_str());
    bnet_impl_JsonBuilder_AddKeyValue_char(w, "country", bnet_CountryEnumToString(data->country));
    bnet_impl_JsonBuilder_AddKeyValue_char(w, "language", bnet_LanguageEnumToString(RemapCodes8And11(static_cast<int>(data->language))));
    bnet_impl_JsonBuilder_AddKeyValue_bool(w, "coppa_compliant", data->coppaCompliant);
    bnet_impl_JsonBuilder_AddKeyValue_bool(w, "news_offers_opt_in", data->newsOffersOptIn);

    if (bnet_GlobalInfo_GetProduct(client)->clientId[0] != 0) {
        bnet_impl_JsonBuilder_AddKeyValue_char(w, "client_id", bnet_GlobalInfo_GetProduct(client)->clientId);
    }

    if (data->username.length > 0) {
        bnet_impl_JsonBuilder_AddKeyValue_char(w, "username", data->username.c_str());
    }

    if (data->legalDocumentIds.count != 0) {
        bnet_impl_JsonBuilder_ArrayBegin_char(w, "legal_document_ids");
        const uint32_t* it = data->legalDocumentIds.begin();
        const uint32_t* end = data->legalDocumentIds.end();
        while (it != end) {
            BnetFetchById(w, *it);
            ++it;
        }
        bnet_impl_JsonBuilder_ArrayEnd(w);
    }

    bool verifyFirst = data->verifyEmailFirst;
    reinterpret_cast<bnet::_impl::JsonBuilder*>(w)->AddSeparator();
    bnet_impl_JsonBuilder_AddKey(w, "verify_email_first");
    WriteFixedStr(w, bnet_impl_detail_ToValue_ctor_bool(verifyFirst));
    bnet_impl_JsonBuilder_ObjectEnd(w);
}
