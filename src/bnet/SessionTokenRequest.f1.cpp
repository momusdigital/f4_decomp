// Functions of bnet/SessionTokenRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <chrono>
#include <new>

// @f4 0x1426da2a0
// src: RTTI 0x1426da2a0

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern const char str_Expiration_point_was_set_before_the_refr[];
extern const char str_platform_response_external_account_not_f[];

namespace bnet {

struct HttpResponse {
    uint8_t unk00[4];
    uint32_t status;
};

struct HandlerQueue {
    uint8_t unk00[0x10];
};

struct HandlerData;
struct RequestResult;
struct AuthBlock;
struct OptionalUInt;
struct ExternalAccountDescriptor;
struct CompositeRecord;

template <size_t N>
struct FixedString {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[N];

    FixedString(const FixedString&);
    const char* c_str() const {
        return (capacity == begin) ? buffer : begin;
    }
    ~FixedString() {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

typedef FixedString<0x20> FixedStringPlatform;
typedef FixedString<0x28> FixedString48;
typedef FixedString<0x40> FixedString64;
typedef FixedString<0x80> FixedString128;

struct FixedStringToken {
    char* begin;
    char* end;
    char* capacity;
    size_t length;
    char buffer[0x7d0];

    FixedStringToken(FixedStringToken&& o);

    ~FixedStringToken() {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }
};

struct String16 {
    void* data;
    uint64_t unk08;
    String16() : data(0), unk08(0) {}

    FixedString128 bnet_JsonSubString_str() const;
    FixedString64 bnet_JsonSubString_str_64_1() const;
    FixedString48 bnet_JsonSubString_str_40_1() const;
    FixedStringPlatform bnet_JsonSubString_str_32_1() const;
    FixedStringToken bnet_JsonSubString_str_2000_1() const;
};

struct OptionalUInt {
    uint32_t value;
    uint8_t hasValue;
    uint8_t unk05[3];

    OptionalUInt() : hasValue(0) {}
    OptionalUInt(const OptionalUInt& other) {
        hasValue = other.hasValue;
        value = other.hasValue ? other.value : value;
    }
    OptionalUInt& operator=(const OptionalUInt& other) {
        if (other.hasValue) {
            new (&value) uint32_t(other.value);
            hasValue = 1;
        }
        return *this;
    }
    ~OptionalUInt() {
        if (hasValue)
            hasValue = 0;
    }
};

struct DateTime {
    int64_t ticks;
    DateTime() : ticks(0) {}
};

struct TextContext {
    void* handler;
    void* json;

    DateTime bnet_SessionTokenRequest_ApplyResponse_helper(const char* key) const;
    inline int64_t getTime(const char* key) const {
        DateTime d = bnet_SessionTokenRequest_ApplyResponse_helper(key);
        return d.ticks;
    }
};

struct AuthBlock {
    FixedStringToken token;
    int64_t timeToExpire;
    int64_t timeToRefresh;

    AuthBlock(FixedStringToken&& t, int64_t exp, int64_t ref)
        : token(static_cast<FixedStringToken&&>(t)), timeToExpire(exp), timeToRefresh(ref) {}
};

struct ExternalAccountDescriptor {
    uint8_t unk00[0x130];
    ExternalAccountDescriptor(const ExternalAccountDescriptor&);
    ~ExternalAccountDescriptor();
};

struct CompositeRecord {
    uint8_t unk00[0xa30];
    ~CompositeRecord();
};

struct RequestResult {
    HandlerData* data;
    uint64_t code;
    ~RequestResult();
};

struct HandlerData {
    uint8_t unk00[0x10];
    uint8_t ready;
    uint8_t unk11[7];
    HandlerQueue queue;
    uint8_t unk28[0xa18];
    void* token;

    inline void enqueue(const CompositeRecord& rec);
};

class SessionRefreshRequest {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual RequestResult OnResponse(HttpResponse* response);
    virtual RequestResult report(uint64_t code);
    virtual void unk28();
    virtual void log(const char* message);

    uint8_t m_unk08[0x22640];
    HandlerData* m_data;
    uint8_t unk22650[0x18];
    uint8_t m_flag;
};

} // namespace bnet

void bnet_HttpRequest_SetResponseInfo_SessionAuthResult(bnet::SessionRefreshRequest* handler, bnet::HttpResponse* response);
uint32_t bnet_HttpResponse_GetCode(bnet::HttpResponse* response);
void* bnet_StatusCodeToUslError(uint32_t status, uint32_t code);
bool bnet_HttpResponse_HasError(bnet::HttpResponse* response);
void* bnet_HttpResponse_GetData(bnet::HttpResponse* response);
int bnet_ElementNode_GetNode(void* json, const char* key, void** value);
int bnet_ElementNode_GetString(void* json, const char* key, bnet::String16* value);
bnet::OptionalUInt bnet_SessionAuthTypeStringToEnum(const char* str);
bnet::ExternalAccountDescriptor bnet_SessionExternalAccountInfo_ctor_FixedString(
    bnet::FixedString64 sessionType,
    bnet::FixedStringPlatform platform,
    bnet::FixedString48 accountId,
    bnet::FixedString48 secondary);
bnet::ExternalAccountDescriptor bnet_SessionExternalAccountInfo_ctor(const bnet::ExternalAccountDescriptor& src);
bnet::FixedStringToken* bnet_impl_detail_FixedString_ctor_char_2000(bnet::FixedStringToken* dst, bnet::FixedStringToken* src);
bnet::CompositeRecord bnet_SessionAuthResult_ctor_Session(
    const bnet::AuthBlock& auth,
    bnet::OptionalUInt sessionType,
    bnet::ExternalAccountDescriptor accountInfo,
    bnet::FixedString48&& buid,
    bnet::FixedString48&& master,
    bnet::FixedString64&& username);
void bnet_SessionAuthResult_operator_assign(bnet::HandlerQueue* queue, const bnet::CompositeRecord* record);
void bnet_SessionAuthResult_dtor(bnet::CompositeRecord* record);
void bnet_SessionExternalAccountInfo_dtor(bnet::ExternalAccountDescriptor* desc);
bnet::RequestResult bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_SessionAuthResult(bnet::HandlerData** dataSlot);

inline bnet::FixedStringToken::FixedStringToken(FixedStringToken&& o) {
    bnet_impl_detail_FixedString_ctor_char_2000(this, &o);
}

inline bnet::ExternalAccountDescriptor::~ExternalAccountDescriptor() {
    bnet_SessionExternalAccountInfo_dtor(this);
}

inline bnet::CompositeRecord::~CompositeRecord() {
    bnet_SessionAuthResult_dtor(this);
}

inline void bnet::HandlerData::enqueue(const CompositeRecord& rec) {
    ready = 1;
    bnet_SessionAuthResult_operator_assign(&queue, &rec);
}

bnet::RequestResult bnet::SessionRefreshRequest::OnResponse(bnet::HttpResponse* response)
{
    bnet_HttpRequest_SetResponseInfo_SessionAuthResult(this, response);
    uint32_t status = response->status;
    uint32_t code = bnet_HttpResponse_GetCode(response);
    void* token = bnet_StatusCodeToUslError(status, code);

    if (bnet_HttpResponse_HasError(response) && m_flag == 0) {
        if (token == 0)
            return report(0x1000000000000ull);
        return report(reinterpret_cast<uint64_t>(token));
    }

    void* platform;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(response), "platform.response", &platform)) {
        log("\"platform.response\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 sessionToken;
    if (bnet_ElementNode_GetString(platform, "session_token", &sessionToken)) {
        log("\"session_token\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 buidString;
    if (bnet_ElementNode_GetString(platform, "buid", &buidString)) {
        log("\"buid\" not found in Json");
        return report(0x2000000000005ull);
    }

    String16 masterString;
    bnet_ElementNode_GetString(platform, "master_account_id", &masterString);

    String16 usernameString;
    if (bnet_ElementNode_GetString(platform, "username", &usernameString)) {
        log("\"username\" not found in Json");
        return report(0x2000000000005ull);
    }

    int64_t expire;
    int64_t refresh;
    {
        TextContext textContext = { this, platform };
        expire = textContext.getTime("time_to_expire");
        if (expire == 0)
            return report(0x2000000000005ull);

        refresh = textContext.getTime("time_to_refresh");
        if (refresh == 0)
            return report(0x2000000000005ull);

        if (expire < refresh) {
            log(str_Expiration_point_was_set_before_the_refr);
            return report(0x2000000000006ull);
        }
    }

    OptionalUInt sessionType;
    {
        String16 sessionTypeString;
        if (bnet_ElementNode_GetString(platform, "session_type", &sessionTypeString) == 0) {
            sessionType = bnet_SessionAuthTypeStringToEnum(sessionTypeString.bnet_JsonSubString_str().c_str());
        }
    }

    void* external;
    if (bnet_ElementNode_GetNode(platform, "external_account", &external)) {
        log(str_platform_response_external_account_not_f);
        return report(0x2000000000005ull);
    }

    String16 externalUsernameString;
    bnet_ElementNode_GetString(external, "external_username", &externalUsernameString);
    String16 externalPlatformString;
    bnet_ElementNode_GetString(external, "external_platform", &externalPlatformString);
    String16 externalAccountIdString;
    bnet_ElementNode_GetString(external, "external_account_id", &externalAccountIdString);
    String16 externalSecondaryString;
    bnet_ElementNode_GetString(external, "external_secondary_id", &externalSecondaryString);

    HandlerData** dataSlot = &m_data;
    (*dataSlot)->token = token;

    (*dataSlot)->enqueue(bnet_SessionAuthResult_ctor_Session(
        AuthBlock(sessionToken.bnet_JsonSubString_str_2000_1(), expire, refresh),
        sessionType,
        bnet_SessionExternalAccountInfo_ctor(bnet_SessionExternalAccountInfo_ctor_FixedString(
            externalUsernameString.bnet_JsonSubString_str_64_1(),
            externalPlatformString.bnet_JsonSubString_str_32_1(),
            externalAccountIdString.bnet_JsonSubString_str_40_1(),
            externalSecondaryString.bnet_JsonSubString_str_40_1())),
        buidString.bnet_JsonSubString_str_40_1(),
        masterString.bnet_JsonSubString_str_40_1(),
        usernameString.bnet_JsonSubString_str_64_1()));

    return bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_SessionAuthResult(dataSlot);
}
