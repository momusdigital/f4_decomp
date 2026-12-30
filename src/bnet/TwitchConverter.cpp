// Functions of bnet/TwitchConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426c4e50
namespace bnet {
class ElementNode;
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};
}

struct JsonStringView {
    const char* data;
    size_t length;
};

struct AccountData {
    uint64_t f00; uint64_t f08; uint64_t f10; uint64_t f18;
    uint64_t f20; uint64_t f28; uint64_t f30; uint64_t f38;
    uint64_t f40;
    JsonStringView username;
    uint64_t f58; uint64_t f60; uint64_t f68; uint64_t f70;
    uint64_t f78; uint64_t f80; uint64_t f88; uint64_t f90;
    uint64_t f98; uint64_t fa0;
    JsonStringView email;
    uint64_t fb8; uint64_t fc0; uint64_t fc8; uint64_t fd0;
    uint64_t fd8; uint64_t fe0; uint64_t fe8; uint64_t ff0;
    uint64_t ff8; uint64_t f100; uint64_t f108; uint64_t f110;
    uint64_t f118; uint64_t f120;
    bool hasTwitch;
};

struct ErrorMessage {
    uint64_t capacity;
    size_t length;
    char firstChar;
};

extern int bnet_ElementNode_GetNode(const bnet::ElementNode* json, const char* key, const bnet::ElementNode** out);
extern AccountData* bnet_impl_Memory_New_bnet_TwitchAccountInfoResult();
extern int bnet_ElementNode_GetString(const bnet::ElementNode* json, const char* key, JsonStringView* out);
extern void bnet_JsonSubString_CopyTo_40_1(const JsonStringView* value, AccountData* account);
extern void bnet_JsonSubString_CopyTo_64_1(const JsonStringView* value, JsonStringView* dest);
extern void bnet_JsonSubString_CopyTo_96_1(const JsonStringView* value, JsonStringView* dest);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(ErrorMessage* error, const char* text, size_t length);

struct AccountHandle {
    AccountData* account;
    void (*deleter)(AccountData*);

    AccountHandle() : account(0), deleter(0) {}
    AccountHandle(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}

    ~AccountHandle() {
        if (account && deleter) {
            deleter(account);
        }
    }
};

extern AccountHandle bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(AccountData* ptr);

// bnet::UniquePtr<bnet::TwitchAccountInfoResult>, named after its destructor.
class bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor {
public:
    bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor() : account(0), deleter(0) {}
    bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor(AccountData* ptr, void (*del)(AccountData*)) : account(ptr), deleter(del) {}
    ~bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor();

    AccountData* account;
    void (*deleter)(AccountData*);
};
typedef bnet_UniquePtr_bnet_TwitchAccountInfoResult_dtor TwitchAccountPtr;

namespace bnet {
class TwitchConverter {
public:
    static TwitchAccountPtr CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error);
};
}

// src: PDB 1.10.155 0x1426c4e50
TwitchAccountPtr bnet::TwitchConverter::CreateTwitchAccountData(const ElementNode& json, BNetError& errorCode, ErrorMessage& error) {
    errorCode = BNET_OK;

    const ElementNode* accountJson;
    if (bnet_ElementNode_GetNode(&json, "account", &accountJson) != 0) {
        errorCode = static_cast<BNetError>(0x2000000000005ULL);
        error.length = 0;
        error.firstChar = 0;
        size_t len = bnet_impl_StringUtil_CodePointLength_char("\"account\" not found in Json");
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(&error, "\"account\" not found in Json", len);
        return TwitchAccountPtr();
    }

    AccountHandle handle = bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(bnet_impl_Memory_New_bnet_TwitchAccountInfoResult());
    AccountData* account = handle.account;
    account->hasTwitch = true;

    const ElementNode* authJson;
    if (bnet_ElementNode_GetNode(accountJson, "authentications", &authJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    const ElementNode* twitchJson;
    if (bnet_ElementNode_GetNode(authJson, "twitch", &twitchJson) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView accountId = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_account_id", &accountId) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView username = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_username", &username) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    JsonStringView email = { 0, 0 };
    if (bnet_ElementNode_GetString(twitchJson, "service_email", &email) != 0) {
        account->hasTwitch = false;
        handle.account = 0;
        return TwitchAccountPtr(account, handle.deleter);
    }

    bnet_JsonSubString_CopyTo_40_1(&accountId, account);
    bnet_JsonSubString_CopyTo_64_1(&username, &account->username);
    bnet_JsonSubString_CopyTo_96_1(&email, &account->email);

    handle.account = 0;
    return TwitchAccountPtr(account, handle.deleter);
}
