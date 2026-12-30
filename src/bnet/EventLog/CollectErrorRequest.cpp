// Functions of bnet/EventLog/CollectErrorRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <new>
#include "shared/Input.h"
#include "shared/WideStringStorage.h"

// @f4 0x14260c170
namespace ns_bnet_EventLog_CollectErrorRequest_dtor {
namespace bnet_std { struct void_t; }
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

namespace bnet
{
    class HttpResponseInfo;

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        ~HttpRequestBase_bnet_BaseHttpRequest_dtor();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_bnet_impl_JsonBuilder_dtor
    {
    public:
        ~Buffer_bnet_impl_JsonBuilder_dtor();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_bnet_BaseHttpRequest_dtor
    {
    public:
        virtual ~HttpRequest();
        Buffer_bnet_impl_JsonBuilder_dtor buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_bnet_EventLog_CollectLogRequest_dtor : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >
    {
    public:
        void bnet_EventLog_CollectErrorRequest_dtor();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_bnet_EventLog_CollectLogRequest_dtor::bnet_EventLog_CollectErrorRequest_dtor()
    {
        if (extraBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >;
}
}   // namespace ns_bnet_EventLog_CollectErrorRequest_dtor

// @f4 0x14260d440
struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo_bnet_std(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_EventLog_CollectErrorRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(output, &owner->target);
    }
    return output;
}

// @f4 0x14260d680
namespace ns_bnet_EventLog_CollectErrorRequest_BuildUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace EventLog
{
class CollectErrorRequest
{
public:
    static Url BuildUrl(const char* signatureHash);
};
}
}

// src: PDB 1.10.155 0x14260d680
Url bnet::EventLog::CollectErrorRequest::BuildUrl(const char* signatureHash)
{
    Url url("/log/collect_errordata");
    bnet_Url_AppendQuery(&url, "signature_hash", signatureHash);
    return url;
}
}   // namespace ns_bnet_EventLog_CollectErrorRequest_BuildUrl

// @f4 0x14260e860
struct RequestStorage
{
    unsigned char unk00[0x22668];
    WideStringStorage text;
};

// src: inferred from the wide-character buffer and its capacity
const wchar_t* bnet_EventLog_CollectErrorRequest_GetEndpoint(const RequestStorage* request)
{
    const WideStringStorage& text = request->text;
    return static_cast<size_t>(text.capacity()) > 0 ? text.begin : text.inlineBuffer;
}
