// Functions of bnet/IsAccountLinkableRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BNetHttpResponse.h"

// @f4 0x142656110
struct CbBase;
struct RequestOptions;

extern const char* bnet_ENDPOINT_4;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

enum Platform
{
};

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

Request MakePlatformRequest(const char* apPath, Platform aePlatform);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

class IsAccountLinkableRequest : public HttpRequest<Callback<bool, HttpResponseInfo> >
{
public:
    IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase& arCallback);

    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddUserToken_User(const RequestOptions* apOptions);
    void bnet_BaseHttpRequest_AddBEAMPlatform();
};

// src: RTTI 0x142656110 (vftable ??_7IsAccountLinkableRequest@bnet@@6B@; base ctor and MakePlatformRequest from their decorated names)
IsAccountLinkableRequest::IsAccountLinkableRequest(const void* apContext, const RequestOptions* apOptions, Platform aePlatform, const void* apUnused, const CbBase& arCallback)
    : HttpRequest<Callback<bool, HttpResponseInfo> >(1, apContext, MakePlatformRequest(bnet_ENDPOINT_4, aePlatform).c_str(), 0, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddUserToken_User(apOptions);
    bnet_BaseHttpRequest_AddBEAMPlatform();
}

}

// @f4 0x1426562e0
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
    const char* p0;
    uint64_t pad08;
    const char* p10;
    uint64_t pad18;
    char buf20[0x80];
    ~BNetParsed() {
        if (p0) {
            bnet_impl_detail_ToValue_ctor_helper((void*)p0);
        }
    }
    const char* CStr() const {
        if (p10 == p0) {
            return buf20;
        }
        return p0;
    }
};

struct BNetJsonVal {
    uint64_t f0;
    uint64_t f8;
    BNetJsonVal() : f0(0), f8(0) {}
    BNetParsed bnet_JsonSubString_str() throw(...);
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t canLink;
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
void __fastcall bnet_HttpRequest_SetResponseInfo_bool(BNetHandler* self, BNetHttpResponse* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int __fastcall bnet_ElementNode_GetBool(void* json, const char* key, uint8_t* outBool);
int __fastcall bnet_ElementNode_GetString(void* json, const char* key, BNetJsonVal* outVal);
void __fastcall bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(BNetResultPtr* out, BNetResponseData** src) throw(...);
}

inline BNetResultPtr::BNetResultPtr(const BNetResultPtr& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_bool(this, (BNetResponseData**)&other);
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
BNetResultPtr BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_bool(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetResponseData* initRes = this->result;
    initRes->hasData = 1;
    initRes->canLink = 0;
    uint8_t canLink = 0;
    if (bnet_ElementNode_GetBool(bnet_HttpResponse_GetData(resp), "can_link", &canLink) != 0) {
        this->LogError("\"can_link\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetJsonVal val;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(resp), "message", &val) == 0) {
        this->LogError(val.bnet_JsonSubString_str().CStr());
    }

    BNetResponseData* res = this->result;
    res->hasData = 1;
    res->canLink = canLink;
    return *reinterpret_cast<BNetResultPtr*>(&this->result);
}
