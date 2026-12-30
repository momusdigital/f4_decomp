// Functions of bnet/EventLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>
#include <algorithm>

// @f4 0x142606f50
namespace ns_bnet_EventLog_AddGenericHeader {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N, bool B1, bool B2, class A>
class FixedString {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String;
typedef bnet::_impl::JsonBuilder JsonBuilder;

struct Context;

// The settings the context returns (only the members read here).
struct ContextObject
{
    uint8_t unk00[0x80];
    char acGameVersion[0x5b0];        // 0x080
    uint32_t uiPlatformId;            // 0x630
};

// The telemetry service (only the members read here).
struct Telemetry
{
    uint8_t unk00[0x1c769];
    uint8_t ucEnvironment;            // 0x1c769
    String kSessionId;      // 0x1c770
};

extern Telemetry* bnet_g_bnet;
extern const char str_empty[];

// A point in time, passed by value.
struct TimeValue { uint64_t uiValue; };

void bnet_Utilities_GetTimestamp(TimeValue akTime, uint64_t* apSeconds, uint64_t* apMilliseconds);   // splits a time into seconds and milliseconds
ContextObject* bnet_GlobalInfo_GetProduct(const Context* apContext);                     // the context's settings
void bnet_impl_JsonBuilder_ObjectBegin_char(JsonBuilder* apBuilder, const char* apKey);                                    // opens an object member
void bnet_impl_JsonBuilder_AddKeyValue_char(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds a string member
void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds the product id member
void bnet_impl_JsonBuilder_AddKeyValue_bnet_Product_BILoggingPlatform(JsonBuilder* apBuilder, const char* apKey, uint32_t auiValue);                 // adds a number member
void bnet_impl_JsonBuilder_AddKeyValue_int64(JsonBuilder* apBuilder, const char* apKey, uint64_t auiValue);                 // adds a 64-bit number member
void bnet_impl_JsonBuilder_AddKey(JsonBuilder* apBuilder, const char* apKey);                                    // writes a member's key
void bnet_impl_detail_FixedString_Append_char_4096(JsonBuilder* apBuilder, const char* apValue);                                  // writes a string value
void bnet_impl_JsonBuilder_ObjectEnd(JsonBuilder* apBuilder);                                                       // closes the object
const char* bnet_EventLog_BnetEnvironmentEnumToString(uint8_t aucEnvironment);                                                // the environment's name
String bnet_impl_detail_ToValue_ctor_nullptr_t(int aiValue);                                                      // the text of an absent value ("null")

// src: reasoned name, 0x142606f50. Writes the "header" object of a telemetry event.
void bnet_EventLog_AddGenericHeader(const Context* apContext, JsonBuilder* apBuilder, uint64_t auiEventType,
                   const char* apProductId, TimeValue akTime)
{
    uint8_t ucEnvironment = bnet_g_bnet->ucEnvironment;
    uint64_t uiMilliseconds;
    uint64_t uiSeconds;
    bnet_Utilities_GetTimestamp(akTime, &uiSeconds, &uiMilliseconds);
    ContextObject* pObject = bnet_GlobalInfo_GetProduct(apContext);

    bnet_impl_JsonBuilder_ObjectBegin_char(apBuilder, "header");

    const char* pEventType;
    switch (auiEventType)
    {
    case 0: pEventType = "game_start"; break;
    case 1: pEventType = "game_stop"; break;
    case 2: pEventType = "login"; break;
    case 3: pEventType = "logout"; break;
    case 4: pEventType = "game_heartbeat"; break;
    default: pEventType = str_empty; break;
    }
    bnet_impl_JsonBuilder_AddKeyValue_char(apBuilder, "event_type", pEventType);
    bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(apBuilder, "product_id", apProductId);
    bnet_impl_JsonBuilder_AddKeyValue_char(apBuilder, "environment", bnet_EventLog_BnetEnvironmentEnumToString(ucEnvironment));
    bnet_impl_JsonBuilder_AddKeyValue_bnet_Product_BILoggingPlatform(apBuilder, "platform_id",
                  bnet_GlobalInfo_GetProduct(apContext)->uiPlatformId ? bnet_GlobalInfo_GetProduct(apContext)->uiPlatformId : 1);
    bnet_impl_JsonBuilder_AddKeyValue_char(apBuilder, "game_version", pObject->acGameVersion);

    apBuilder->AddSeparator();
    bnet_impl_JsonBuilder_AddKey(apBuilder, "player_ip");
    bnet_impl_detail_FixedString_Append_char_4096(apBuilder, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());
    apBuilder->AddSeparator();
    bnet_impl_JsonBuilder_AddKey(apBuilder, "server_ip");
    bnet_impl_detail_FixedString_Append_char_4096(apBuilder, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());
    apBuilder->AddSeparator();
    bnet_impl_JsonBuilder_AddKey(apBuilder, "server_source");
    bnet_impl_detail_FixedString_Append_char_4096(apBuilder, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());
    apBuilder->AddSeparator();
    bnet_impl_JsonBuilder_AddKey(apBuilder, "server_version");
    bnet_impl_detail_FixedString_Append_char_4096(apBuilder, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());

    bnet_impl_JsonBuilder_AddKeyValue_int64(apBuilder, "timestamp", uiSeconds);
    bnet_impl_JsonBuilder_AddKeyValue_int64(apBuilder, "timestamp_ms", uiMilliseconds);
    bnet_impl_JsonBuilder_AddKeyValue_char(apBuilder, "session_id", bnet_g_bnet->kSessionId.c_str());
    bnet_impl_JsonBuilder_ObjectEnd(apBuilder);
}
}   // namespace ns_bnet_EventLog_AddGenericHeader

// @f4 0x14260d940
namespace ns_bnet_EventLog_CollectErrorData {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* bnet_g_bnet;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_EventLog_CollectErrorData_was_called_but[];
void bnet_Logger_Log_bnet_EventLoggingLogT(int level, const char* message);

struct EventLogResult;
void bnet_AsyncOperationProxy_ctor_2(EventLogResult*);
struct EventLogResult {
    EventLogResult() { bnet_AsyncOperationProxy_ctor_2(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback bnet_MakeCallback_lambda_b03e91aa(const EmptyCallback&);
EventLogResult bnet_EventLog_DoCollectErrorData(const EventData&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectErrorData(const EventData& data);
    };
}

// src: string at 0x143050460
EventLogResult bnet::EventLog::CollectErrorData(const EventData& data)
{
    if (!bnet_g_bnet->features.Enabled(14)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_EventLoggingLogT(5, str_EventLog_CollectErrorData_was_called_but);
        return EventLogResult();
    }
    EmptyCallback handler;
    return bnet_EventLog_DoCollectErrorData(data, bnet_MakeCallback_lambda_b03e91aa(handler));
}
}   // namespace ns_bnet_EventLog_CollectErrorData

// @f4 0x14260db30
namespace ns_bnet_EventLog_CollectLogData {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* bnet_g_bnet;
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_EventLog_CollectLogData_was_called_but_t[];
void bnet_Logger_Log_bnet_EventLoggingLogT(int level, const char* message);

struct EventLogResult;
void bnet_AsyncOperationProxy_ctor_2(EventLogResult*);
struct EventLogResult {
    EventLogResult() { bnet_AsyncOperationProxy_ctor_2(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct LogContext;
struct LogDetails;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback bnet_MakeCallback_lambda_761a9567(const EmptyCallback&);
EventLogResult bnet_EventLog_DoCollectLogData(const EventData&, unsigned int, const LogContext&, const LogDetails&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details);
    };
}

// src: string at 0x143050500
EventLogResult bnet::EventLog::CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details)
{
    if (!bnet_g_bnet->features.Enabled(14)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_EventLoggingLogT(5, str_EventLog_CollectLogData_was_called_but_t);
        return EventLogResult();
    }
    EmptyCallback handler;
    return bnet_EventLog_DoCollectLogData(data, kind, context, details, bnet_MakeCallback_lambda_761a9567(handler));
}
}   // namespace ns_bnet_EventLog_CollectLogData

// @f4 0x14260dd70
namespace ns_bnet_EventLog_CollectLogDataBatch {
class FeatureRegistry {
public:
  virtual bool isEnabled(unsigned feature) const;
};
struct Runtime {
  void *services;
  FeatureRegistry features;
};
extern Runtime *bnet_g_bnet;
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char str_EventLog_CollectLogData_was_called_but_t[], str_EventLog_CollectLogData_was_called_with[], str_EventLog_CollectLogData_was_called_with_2[];
extern void bnet_Logger_Log_bnet_EventLoggingLogT(int level, const char *message, ...);

static inline void logEventError(const char *message) {
  if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
    bnet_Logger_Log_bnet_EventLoggingLogT(5, message);
}

namespace bnet {
namespace EventLog {
struct RequestHandle;
}
} // namespace bnet
extern void bnet_AsyncOperationProxy_ctor_2(bnet::EventLog::RequestHandle *);

namespace bnet {
namespace EventLog {
struct RequestHandle {
  void *operation;
  void *context;
  void *owner;
  long long requestId;
  RequestHandle() { bnet_AsyncOperationProxy_ctor_2(this); }
  ~RequestHandle();
};
struct BatchRange {
  const void *messages;
  size_t count;
};
struct HttpText {
  size_t capacity, length;
  char buffer[512];
};
struct ResponseCallback {
  virtual ~ResponseCallback() {}
  void *context() const { return const_cast<ResponseCallback *>(this); }
  long long id;
  bool enabled;
  void *pending;
  int status, code;
  HttpText headers, message;
  struct OnResponse {
    OnResponse() {}
  } onResponse;
};
// The call passes a private sixteen-byte copy of the batch range.
RequestHandle DoCollectLogDataBatch(unsigned, BatchRange, void *);
} // namespace EventLog
} // namespace bnet

// Construction uses caller-supplied storage and returns its address for the
// submission.
extern bnet::EventLog::ResponseCallback
bnet_MakeCallback_lambda_cb01a838(const bnet::EventLog::ResponseCallback::OnResponse &);

// src: STRING EventLog::CollectLogData
bnet::EventLog::RequestHandle
bnet_EventLog_CollectLogDataBatch(unsigned category, const bnet::EventLog::BatchRange &messages) {
  using namespace bnet::EventLog;
  if (!bnet_g_bnet->features.isEnabled(14)) {
    logEventError(str_EventLog_CollectLogData_was_called_but_t);
    return RequestHandle();
  }
  if (messages.count > 100) {
    logEventError(str_EventLog_CollectLogData_was_called_with);
    return RequestHandle();
  }
  if (!messages.count) {
    logEventError(str_EventLog_CollectLogData_was_called_with_2);
    return RequestHandle();
  }
  return DoCollectLogDataBatch(category, messages,
                       bnet_MakeCallback_lambda_cb01a838(ResponseCallback::OnResponse()).context());
}
}   // namespace ns_bnet_EventLog_CollectLogDataBatch

// @f4 0x14260e620
namespace ns_bnet_EventLog_GenerateSignature {
struct NoHeapPolicy
{
    void Resize(size_t) {}
    char* Data() { return 0; }
};

struct FixedHexString
{
    NoHeapPolicy heap;
    size_t length;
    char data[41];

    FixedHexString()
        : length(0)
    {
        data[0] = 0;
    }

    void Resize(size_t newLength)
    {
        if (newLength > 40)
        {
            heap.Resize(newLength + 1);
            memcpy(heap.Data(), data, length + 1);
        }
        else if (newLength > length)
        {
            memset(data + length, 0, newLength - length + 1);
        }
        else
        {
            data[newLength] = 0;
        }
        length = newLength;
    }
};

struct HeapCharVector
{
    char* first;
    char* last;
    char* end;

    HeapCharVector()
        : first(0)
        , last(0)
        , end(0)
    {
    }

    ~HeapCharVector();

    void Clear()
    {
        last = first;
    }
};

// bnet::_impl::FixedString<1500, 1, 1, StdAllocator<char>>, named after its destructor.
struct bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor
{
    HeapCharVector heap;
    size_t length;
    char inlineBuf[0x5dc];

    bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor()
        : heap()
        , length(0)
    {
        inlineBuf[0] = 0;
        heap.Clear();
    }

    ~bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor();
};

typedef bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor EncodedDigestString;

extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;

size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
uint32_t bnet_TomCryptLibrary_IndexSha1();
void hmac_memory(uint32_t algo, const char* key, uint32_t keyLen, const char* msg, uint32_t msgLen, uint8_t* outDigest, uint32_t* outLen);
bool bnet_ConversionUtil_HexDigest(const uint8_t* digest, size_t digestLen, char* hexOut, size_t hexOutLen);
void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* fmt, const char* text);
bool bnet_ConversionUtil_EncodeToBase64(const char* input, size_t inputLen, EncodedDigestString* output);

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectErrorDataFile
{
// src: PDB 1.10.155 0x14260e620
EncodedDigestString GenerateSignature(const char* message, const char* key)
{
    uint8_t digest[0x80];
    uint32_t digestLen = 0x80;

    hmac_memory(
        bnet_TomCryptLibrary_IndexSha1(),
        key,
        static_cast<uint32_t>(bnet_impl_StringUtil_CodePointLength_char(key)),
        message,
        static_cast<uint32_t>(bnet_impl_StringUtil_CodePointLength_char(message)),
        digest,
        &digestLen);

    FixedHexString hexDigest;
    size_t doubledLen = static_cast<uint32_t>(digestLen * 2);
    size_t maxLen = 40;
    size_t hexLen = std::min(doubledLen, maxLen);
    hexDigest.Resize(hexLen);

    bnet_ConversionUtil_HexDigest(digest, digestLen, hexDigest.data, hexLen);

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 1 && bnet_Logger_s_maxDetail >= 1)
    {
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(1, "Hex digest: %s", hexDigest.data);
    }

    EncodedDigestString result;
    bnet_ConversionUtil_EncodeToBase64(hexDigest.data, hexDigest.length, &result);
    return result;
}
}
}
}
}   // namespace ns_bnet_EventLog_GenerateSignature

// @f4 0x1426771a0
namespace ns_bnet_EventLog_GenerateSignature_2 {
struct NoHeapPolicy
{
    void Resize(size_t) {}
    char* Data() { return 0; }
};

struct FixedHexString
{
    NoHeapPolicy heap;
    size_t length;
    char data[41];

    FixedHexString()
        : length(0)
    {
        data[0] = 0;
    }

    void Resize(size_t newLength)
    {
        if (newLength > 40)
        {
            heap.Resize(newLength + 1);
            memcpy(heap.Data(), data, length + 1);
        }
        else if (newLength > length)
        {
            memset(data + length, 0, newLength - length + 1);
        }
        else
        {
            data[newLength] = 0;
        }
        length = newLength;
    }
};

struct HeapCharVector
{
    char* first;
    char* last;
    char* end;

    HeapCharVector()
        : first(0)
        , last(0)
        , end(0)
    {
    }

    ~HeapCharVector();

    void Clear()
    {
        last = first;
    }
};

// bnet::_impl::FixedString<1500, 1, 1, StdAllocator<char>>, named after its destructor.
struct bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor
{
    HeapCharVector heap;
    size_t length;
    char inlineBuf[0x5dc];

    bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor()
        : heap()
        , length(0)
    {
        inlineBuf[0] = 0;
        heap.Clear();
    }

    ~bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor();
};

typedef bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor EncodedDigestString;

extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;

size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
uint32_t bnet_TomCryptLibrary_IndexSha1();
void hmac_memory(uint32_t algo, const char* key, uint32_t keyLen, const char* msg, uint32_t msgLen, uint8_t* outDigest, uint32_t* outLen);
bool bnet_ConversionUtil_HexDigest(const uint8_t* digest, size_t digestLen, char* hexOut, size_t hexOutLen);
void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* fmt, const char* text);
bool bnet_ConversionUtil_EncodeToBase64(const char* input, size_t inputLen, EncodedDigestString* output);

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x1426771a0
EncodedDigestString GenerateSignature(const char* message, const char* key)
{
    uint8_t digest[0x80];
    uint32_t digestLen = 0x80;

    hmac_memory(
        bnet_TomCryptLibrary_IndexSha1(),
        key,
        static_cast<uint32_t>(bnet_impl_StringUtil_CodePointLength_char(key)),
        message,
        static_cast<uint32_t>(bnet_impl_StringUtil_CodePointLength_char(message)),
        digest,
        &digestLen);

    FixedHexString hexDigest;
    size_t doubledLen = static_cast<uint32_t>(digestLen * 2);
    size_t maxLen = 40;
    size_t hexLen = std::min(doubledLen, maxLen);
    hexDigest.Resize(hexLen);

    bnet_ConversionUtil_HexDigest(digest, digestLen, hexDigest.data, hexLen);

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 1 && bnet_Logger_s_maxDetail >= 1)
    {
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(1, "Hex digest: %s", hexDigest.data);
    }

    EncodedDigestString result;
    bnet_ConversionUtil_EncodeToBase64(hexDigest.data, hexDigest.length, &result);
    return result;
}
}
}
}
}   // namespace ns_bnet_EventLog_GenerateSignature_2
