// Functions of bnet/EventLog/CollectLogRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14260b5f0
namespace ns_bnet_EventLog_CollectLogRequest_ctor_uint64 {
extern const char str_empty;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct CbBase;

// src: reasoned from the allocated and inline string representations
template <class Char>
struct StringSpan
{
    Char* begin;
    Char* end;
};

template <class Char>
struct StringAllocation
{
    StringSpan<Char> used;
    Char* capacityEnd;

    void Release()
    {
        if (used.begin) {
            bnet_impl_detail_ToValue_ctor_helper(used.begin);
            used.begin = nullptr;
            used.end = nullptr;
            capacityEnd = nullptr;
        }
    }
};

template <class Char, size_t Capacity>
struct InlineString
{
    StringAllocation<Char> allocation;
    size_t inlineSize;
    Char inlineText[Capacity];

    const Char* CStr() const
    {
        return allocation.capacityEnd == allocation.used.begin ? inlineText : allocation.used.begin;
    }

    ~InlineString()
    {
        allocation.Release();
    }
};

// src: shared symbol names for the writer and the wide string assignment
class JsonWriter
{
public:
    void BeginObject();
    const char* CStr() const { return text.CStr(); }

private:
    InlineString<char, 4096> text;
    // The remaining writer state is managed by the JSON methods.
    std::aligned_storage<0x70, 8>::type writerState;
};

class FixedWString
{
public:
    FixedWString()
        : allocation(), inlineSize(0)
    {
        inlineText[0] = L'\0';
        allocation.used.end = allocation.used.begin;
    }

    ~FixedWString() { allocation.Release(); }

    void AssignChar(const char* text, size_t length);

    void Assign(const char* text);

private:
    StringAllocation<wchar_t> allocation;
    size_t inlineSize;
    wchar_t inlineText[4048];
};

typedef InlineString<char, 1501> EncodedLog;

namespace bnet_std
{
struct void_t;
}

namespace bnet
{
class HttpResponseInfo;
template <class Result, class Response> class Callback;

// src: RTTI and the base constructor symbol
template <class Handler>
class HttpRequest
{
public:
    HttpRequest(unsigned int service, const void* context, const void* options,
                unsigned int version, const CbBase& callback, bool deferred);
    virtual ~HttpRequest();

protected:
    // The base constructor manages the HTTP state before the JSON writer.
    std::aligned_storage<0x215d0, 8>::type httpRequestState;
    JsonWriter writer;
};

// src: MakeCollectLogDataRequest return type
class Request : public InlineString<char, 4016>
{
};

Request MakeCollectLogDataRequest(const char* text);
}

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(JsonWriter* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* writer, const char* key, const char* value);
const char* bnet_EventLogType_EnvironmentEnumToString(int environment);
void bnet_impl_JsonBuilder_ObjectBegin_char(JsonWriter* writer, const char* key);
void bnet_impl_JsonBuilder_AddKeyObject(JsonWriter* writer, const char* key, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* writer);
EncodedLog bnet_EventLog_GenerateSignature(const char* json, const void* context);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

inline void FixedWString::Assign(const char* text)
{
    AssignChar(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
}

namespace bnet
{
namespace EventLog
{
namespace
{
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > CollectLogHttpRequest;

// src: RTTI
class CollectLogRequest : public CollectLogHttpRequest
{
public:
    CollectLogRequest(const void* client, const char* productId, const void* encodingContext,
                      const char* eventType, int environment, const char* header, const char* payload,
                      const CbBase& callback);
    virtual ~CollectLogRequest();

private:
    FixedWString requestBody;
};

CollectLogRequest::CollectLogRequest(const void* client, const char* productId,
                                     const void* encodingContext, const char* eventType,
                                     int environment, const char* header, const char* payload,
                                     const CbBase& callback)
    : CollectLogHttpRequest(14, client, &str_empty, 1, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    writer.BeginObject();
    if (productId)
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&writer, "product_id", productId);

    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "event_type", eventType);
    bnet_impl_JsonBuilder_AddKeyValue_char(&writer, "environment", bnet_EventLogType_EnvironmentEnumToString(environment));
    bnet_impl_JsonBuilder_ObjectBegin_char(&writer, "logdata");
    bnet_impl_JsonBuilder_AddKeyObject(&writer, "header", header);
    bnet_impl_JsonBuilder_AddKeyObject(&writer, "payload", payload);
    bnet_impl_JsonBuilder_ObjectEnd(&writer);
    bnet_impl_JsonBuilder_ObjectEnd(&writer);

    requestBody.Assign(MakeCollectLogDataRequest(
        bnet_EventLog_GenerateSignature(writer.CStr(), encodingContext).CStr()).CStr());
}
}
}
}
}   // namespace ns_bnet_EventLog_CollectLogRequest_ctor_uint64

// @f4 0x14260f170
namespace ns_bnet_EventLog_CollectLogRequest_SetEndpoint {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);

namespace bnet {
class Request {
public:
    char* begin;
    char* end;
    char* capacityEnd;
    size_t length;
    char inlineText[4000];
    unsigned char uiUnknownFC0;
    char delimiter;

    const char* c_str() const {
        const char* text = begin;
        if (capacityEnd == text)
            text = inlineText;
        return text;
    }
    ~Request() {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }
};
Request MakeCollectLogDataRequest(const char* logData);
}

class FixedWString {
public:
    FixedWString& operator=(const char* text) {
        AssignChar(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
        return *this;
    }
    void AssignChar(const char* text, size_t count);
};

namespace bnet {
namespace EventLog {
namespace {
class CollectLogRequest {
public:
    char unk[0x22668];
    FixedWString destination;
    void AssignLogData(const char* logData);
};
}
}
}

// src: PC_PDB_2019 0x14260f170
void bnet::EventLog::CollectLogRequest::AssignLogData(const char* logData)
{
    destination = bnet::MakeCollectLogDataRequest(logData).c_str();
}
}   // namespace ns_bnet_EventLog_CollectLogRequest_SetEndpoint
