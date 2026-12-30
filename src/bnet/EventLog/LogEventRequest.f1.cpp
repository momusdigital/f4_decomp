// Functions of bnet/EventLog/LogEventRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x142676b30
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
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text into its buffer.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
    const char* c_str() const { return kText.c_str(); }

    FixedString<0x1070, true, true, StdAllocator<char> > kText;
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String;
typedef bnet::_impl::FixedString<0x20, true, true, bnet::_impl::StdAllocator<char> > ShortString;

// The JSON writer of a request body.
class JsonWriter : public bnet::_impl::JsonBuilder {
public:
    void BeginObject();
};

// The map's DynFixedString: a FixedString of 0xfb0 characters.
class LocalDynFixedString {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0xfb0];
};

unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* apText);   // std::char_traits<char>::length

// The map's FixedWString: wide text with inline storage, assigned from narrow text.
class LocalFixedWString {
public:
    LocalFixedWString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void AssignChar(const char* apText, unsigned __int64 auiLength);
    // Assigns narrow text with its terminator.
    void Assign(const char* apText) { AssignChar(apText, bnet_impl_StringUtil_CodePointLength_char(apText) + 1); }

    std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > kHeap;
    unsigned __int64 uiLength;
    wchar_t acBuffer[1];
};

struct CbBase;
namespace bnet_std { struct void_t; }

namespace bnet {

class HttpResponseInfo;
template <class T, class U> class Callback;

// An HTTP request of the library (layout only; its constructor is the library's).
template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char acStorage[0x215d0];
    JsonWriter m_kBody;                     // 0x215d8: the request body
};

namespace EventLog {

// Posts an event to the log service.
class LogEventRequest : public HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > {
public:
    LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg, unsigned __int64 auiEventType,
        unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid, const char* apBuid, const CbBase& arCallback);
    virtual ~LogEventRequest();

    LocalFixedWString kPath;           // 0x22668
};

}  // namespace EventLog
}  // namespace bnet

struct Telemetry {
    unsigned char acReserved[0x1c769];
    unsigned char ucEnvironment;            // 0x1c769
};

extern Telemetry* bnet_g_bnet;
extern const char str_empty[];   // ""

void bnet_BaseHttpRequest_AddBNETKey(bnet::EventLog::LogEventRequest* apRequest);                                          // sets the request up
void bnet_BaseHttpRequest_AddContentType(bnet::EventLog::LogEventRequest* apRequest, const char* apContentType);               // sets the content type
void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, unsigned __int64 auiValue);   // adds a number member
const char* bnet_EventLog_EventTypeEnumToLoggingString(unsigned __int64 auiEventType);                                                // the event type's name
const char* bnet_EventLogType_EnvironmentEnumToString(unsigned int auiProduction);                                                   // the environment's name
void bnet_impl_JsonBuilder_AddKeyValue_char(bnet::_impl::JsonBuilder* apBuilder, const char* apKey, const char* apValue);         // adds a string member
void bnet_impl_JsonBuilder_ObjectBegin_char(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // opens an object member
void bnet_EventLog_AddGenericHeader(const void* apContext, bnet::_impl::JsonBuilder* apBuilder, unsigned __int64 auiEventType,
    unsigned __int64 auiProductId, unsigned __int64 auiTime);                                            // writes the event header
void bnet_impl_JsonBuilder_AddKey(bnet::_impl::JsonBuilder* apBuilder, const char* apKey);                              // writes a member's key
String bnet_impl_detail_ToValue_ctor_nullptr_t(int aiValue);                                                             // the text of an absent value ("null")
void bnet_impl_detail_FixedString_Append_char_4096(bnet::_impl::JsonBuilder* apBuilder, const char* apValue);                            // writes a string value
double* bnet_InternalBNet_GetHeartbeatInterval(Telemetry* apTelemetry, double* apInterval);                             // the heartbeat interval in seconds
void bnet_impl_JsonBuilder_ObjectEnd(bnet::_impl::JsonBuilder* apBuilder);                                                 // closes an object
bool bnet_GlobalInfo_HasBNETKey(const void* apContext);                                                               // whether paths name the product
int bnet_impl_detail_FixedString_format_20_1(ShortString* apText, const char* apFormat, unsigned __int64 auiValue);       // formats into a string
bnet::_impl::FixedString<0x708, true, false, bnet::_impl::StdAllocator<char> > bnet_EventLog_GenerateSignature_2(const char* apBody, unsigned __int64 auiPathArg);                         // the log path's prefix
LocalDynFixedString BuildCollectLogDataPath(const char* apPrefix, const char* apProductId);

// src: RTTI bnet::EventLog::LogEventRequest (its constructor, 0x142676b30)
bnet::EventLog::LogEventRequest::LogEventRequest(const void* apContext, unsigned __int64 auiProductId, unsigned __int64 auiPathArg,
    unsigned __int64 auiEventType, unsigned __int64 auiReason, unsigned __int64 auiTime, const char* apPersistentUuid,
    const char* apBuid, const CbBase& arCallback)
    : HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> >(14, apContext, str_empty, 1, arCallback, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");

    const unsigned int uiProduction = static_cast<unsigned char>(bnet_g_bnet->ucEnvironment - 3) <= 2;
    m_kBody.BeginObject();
    if (auiProductId)
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&m_kBody, "product_id", auiProductId);
    bnet_impl_JsonBuilder_AddKeyValue_char(&m_kBody, "event_type", bnet_EventLog_EventTypeEnumToLoggingString(auiEventType));
    bnet_impl_JsonBuilder_AddKeyValue_char(&m_kBody, "environment", bnet_EventLogType_EnvironmentEnumToString(uiProduction));
    bnet_impl_JsonBuilder_ObjectBegin_char(&m_kBody, "logdata");
    bnet_EventLog_AddGenericHeader(apContext, &m_kBody, auiEventType, auiProductId, auiTime);
    bnet_impl_JsonBuilder_ObjectBegin_char(&m_kBody, "payload");

    if (apPersistentUuid && *apPersistentUuid) {
        bnet_impl_JsonBuilder_AddKeyValue_char(&m_kBody, "persistent_uuid", apPersistentUuid);
    } else {
        m_kBody.AddSeparator();
        bnet_impl_JsonBuilder_AddKey(&m_kBody, "persistent_uuid");
        bnet_impl_detail_FixedString_Append_char_4096(&m_kBody, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());
    }

    if (apBuid && *apBuid) {
        bnet_impl_JsonBuilder_AddKeyValue_char(&m_kBody, "buid", apBuid);
    } else {
        m_kBody.AddSeparator();
        bnet_impl_JsonBuilder_AddKey(&m_kBody, "buid");
        bnet_impl_detail_FixedString_Append_char_4096(&m_kBody, bnet_impl_detail_ToValue_ctor_nullptr_t(0).c_str());
    }

    if (auiEventType == 4) {
        double dInterval;
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&m_kBody, "interval", static_cast<unsigned __int64>(*bnet_InternalBNet_GetHeartbeatInterval(bnet_g_bnet, &dInterval) * 1000.0));
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&m_kBody, "heartbeat_type", auiReason);
    } else if (auiEventType == 0) {
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&m_kBody, "start_reason", auiReason);
    } else if (auiEventType == 1) {
        bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(&m_kBody, "stop_reason", auiReason);
    }

    bnet_impl_JsonBuilder_ObjectEnd(&m_kBody);
    bnet_impl_JsonBuilder_ObjectEnd(&m_kBody);
    bnet_impl_JsonBuilder_ObjectEnd(&m_kBody);
    bnet_impl_StringUtil_CodePointLength_char(m_kBody.c_str());

    const char* pProductId = 0;
    ShortString kProductId;
    if (bnet_GlobalInfo_HasBNETKey(apContext) && auiProductId) {
        bnet_impl_detail_FixedString_format_20_1(&kProductId, "%llu", auiProductId);
        pProductId = kProductId.c_str();
    }
    kPath.Assign(BuildCollectLogDataPath(bnet_EventLog_GenerateSignature_2(m_kBody.c_str(), auiPathArg).c_str(), pProductId).c_str());
}
