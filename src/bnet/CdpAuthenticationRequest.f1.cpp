// Functions of bnet/CdpAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <new>
#include <type_traits>
#include <emmintrin.h>
#include "shared/HttpResp.h"

// @f4 0x1426dc7d0

struct JsonObject;

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern const char str_token[];
extern const char str_token_not_found_in_Json[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// src: reasoned name for the string constructed from the authentication token.
struct FixedString
{
    struct Storage
    {
        char* heapBuffer;
        size_t length;
        size_t capacity;
    };

    Storage storage;
    char inlineBuffer[1808];

    FixedString(FixedString&& other);
    FixedString(struct TokenText&& other);

    ~FixedString() throw()
    {
        if (storage.heapBuffer)
        {
            bnet_impl_detail_ToValue_ctor_helper(storage.heapBuffer);
            *reinterpret_cast<__m128i*>(&storage) = _mm_setzero_si128();
            storage.capacity = 0;
        }
    }

};

// The token as it is read, before it is kept.
struct TokenText
{
    struct Storage
    {
        char* heapBuffer;
        size_t length;
        size_t capacity;
    };

    Storage storage;
    char inlineBuffer[1808];


    ~TokenText() throw()
    {
        if (storage.heapBuffer)
        {
            bnet_impl_detail_ToValue_ctor_helper(storage.heapBuffer);
            *reinterpret_cast<__m128i*>(&storage) = _mm_setzero_si128();
            storage.capacity = 0;
        }
    }

};

// src: reasoned name for the heap-owned copy of the parsed token.
struct HeapToken : FixedString
{
    explicit HeapToken(FixedString&& text) :
        FixedString(std::move(text))
    {}

};

struct JsonToken
{
    const char* value;
    size_t length;

    TokenText bnet_JsonSubString_str_1800_1();
};

uint64_t HttpStatusToResult(int statusCode, int serviceError, int responseKind); // src: reasoned name in the symbol map
int bnet_HttpResponse_GetCode(HttpResp* response);
JsonObject* bnet_HttpResponse_GetData(HttpResp* response);
bool bnet_HttpResponse_HasError(HttpResp* response);
int bnet_ElementNode_GetString(JsonObject* json, const char* key, JsonToken* token);

// src: reasoned names from the transfer of the token and its deleter.
struct OwnedToken
{
    FixedString* token;
    void (*deleter)(FixedString*);

    ~OwnedToken()
    {
        if (deleter)
            deleter(token);
    }

    __forceinline void Replace(OwnedToken&& other)
    {
        auto oldDeleter = deleter;
        deleter = other.deleter;
        other.deleter = oldDeleter;

        auto oldToken = token;
        token = other.token;
        other.token = oldToken;
        if (other.deleter)
            other.deleter(other.token);
        other.token = nullptr;
    }
};

OwnedToken bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult(FixedString* token);

namespace bnet
{
    struct CdpAuthenticationResult
    {
        void* resultVtable;
        void* context;
        bool hasToken;
        OwnedToken token;
        uint64_t status;
    };

    struct CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult
    {
        CdpAuthenticationResult* result;
        void (*deleter)(CdpAuthenticationResult*);
        explicit CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(CdpAuthenticationResult*& result);
        ~CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult();
    };

    // src: RTTI
    class CdpAuthenticationRequest
    {
    public:
        virtual ~CdpAuthenticationRequest();
        virtual void Begin();
        virtual void Cancel();
        virtual CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult ApplyResponse(HttpResp* response);
        virtual CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult CompleteWithError(uint64_t status);
        virtual void Complete();
        virtual void LogError(const char* message);

        void bnet_HttpRequest_SetResponseInfo_CdpAuthenticationResult(HttpResp* response);
        __forceinline void SetToken(OwnedToken&& replacement)
        {
            CdpAuthenticationResult* completed = result;
            completed->hasToken = true;
            completed->token.Replace(std::move(replacement));
        }

        // src: RTTI for the HTTP request base and the offset of the result.
        std::aligned_storage<0x22640, __alignof(void*)>::type httpRequestState;
        CdpAuthenticationResult* result;
    };
}

// src: reasoned response handler for the authentication token.
bnet::CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult bnet::CdpAuthenticationRequest::ApplyResponse(HttpResp* response)
{
    bnet_HttpRequest_SetResponseInfo_CdpAuthenticationResult(response);

    const int statusCode = response->statusCode;
    const uint64_t status = HttpStatusToResult(statusCode, bnet_HttpResponse_GetCode(response), 1);

    if (bnet_HttpResponse_HasError(response))
    {
        return CompleteWithError(status);
    }

    JsonToken token;
    token.value = nullptr;
    token.length = 0;
    if (bnet_ElementNode_GetString(bnet_HttpResponse_GetData(response), str_token, &token) != 0)
    {
        LogError(str_token_not_found_in_Json);
        return CompleteWithError(0x2000000000005ULL);
    }

    FixedString tokenText(std::move(token.bnet_JsonSubString_str_1800_1()));
    result->status = status;
    void* allocation = bnet_impl_Memory_s_allocator(sizeof(HeapToken));
    SetToken(bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult(new (allocation) HeapToken(std::move(tokenText))));
    return CdpAuthenticationOutput_bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_CdpAuthenticationResult(result);
}
