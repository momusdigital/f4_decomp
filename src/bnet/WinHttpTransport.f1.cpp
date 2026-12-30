// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <winhttp.h>
#include <intrin.h>
#include <Windows.h>
#include <type_traits>
#include <new>
#include <stdexcept>

// @f4 0x1426b6fa0
namespace ns_bnet_WinHttpTransport_AddHeader {
namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};
}

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const wchar_t* bnet_WinHttpTransport_AddHeader_data;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMemory);

uint64_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* pText);

// Wide bnet FixedString with N characters of inline storage; the heap vector is used once it has content.
struct VectorW {
    wchar_t* pFirst;
    wchar_t* pLast;
    wchar_t* pEnd;

    VectorW() : pFirst(0), pLast(0), pEnd(0) {}
    ~VectorW() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <uint32_t N>
struct FixedStringW {
    VectorW kVector;
    uint64_t uiSize;
    wchar_t aStorage[N];        // real inline buffer (Append caps at N - 1)

    FixedStringW() : uiSize(0) { aStorage[0] = 0; kVector.pLast = kVector.pFirst; }
    const wchar_t* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }
    uint64_t size() const { return uiSize; }
};

void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(FixedStringW<2000>* pString, const wchar_t* pText, uint64_t uiLength);

// Byte buffer: inline storage while the vector is empty (same shape as the FixedString above).
template <uint32_t N>
struct ByteBuffer {
    uint8_t* pFirst;
    uint8_t* pLast;
    uint8_t* pEnd;
    uint64_t uiSize;
    uint8_t aStorage[N];        // real inline buffer
};

// Fields of bnet::WinHttpTransport (layout from its constructor 0x1426b69f0); only what this function needs is named.
struct LocalWinHttpTransport {
    uint64_t uiUnknown00;       // Job vtable
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // Observable vtable
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    HINTERNET hRequest;                     // +0x78
    uint64_t uiUnknown80;                   // meaning unknown
    uint64_t uiUnknown88;                   // meaning unknown
    uint32_t uiError;                       // +0x90
    uint32_t uiUnknown94;                   // meaning unknown
    ByteBuffer<0xFA0> kHeaders;   // +0x98
    ByteBuffer<0x1FA0> kBody;     // +0x1058 (guessed name)
    uint64_t uiUnknown3018;                 // meaning unknown
    int64_t iHeaderBytes;                   // +0x3020, starts at 0xa2 (guessed name)
    int32_t iUnknown3028;                   // meaning unknown
};

// A request header as name and value text (guessed; the inline sizes are guesses too).
struct HttpHeader {
    FixedStringW<48> kName;
    FixedStringW<48> kValue;
};

// src: reasoned: builds "name<separator>value" and hands it to WinHttpAddRequestHeaders
bool WinHttpTransport_AddHeader(LocalWinHttpTransport* pTransport, const HttpHeader* pHeader)
{
    FixedStringW<2000> kLine;
    bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(&kLine, pHeader->kName.c_str(), pHeader->kName.size());
    const wchar_t* pSeparator = bnet_WinHttpTransport_AddHeader_data;
    if (!pSeparator) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(&kLine, pSeparator, bnet_impl_StringUtil_CodePointLength_wchar_t(pSeparator));
    }
    bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(&kLine, pHeader->kValue.c_str(), pHeader->kValue.size());
    int iLength = (int)kLine.size();
    pTransport->iHeaderBytes += iLength + 2;
    return WinHttpAddRequestHeaders(pTransport->hRequest, kLine.c_str(), iLength, WINHTTP_ADDREQ_FLAG_ADD_IF_NEW) != 0;
}
}   // namespace ns_bnet_WinHttpTransport_AddHeader

// @f4 0x1426b7590
namespace ns_bnet_WinHttpTransport_DoPump {
// src: reasoned from deallocation of the string's heap storage
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

// src: reasoned from the begin and end pointers and the inline storage
template <class T, size_t InlineCapacity>
struct FixedBuffer {
    T* begin;
    T* end;
    size_t heapCapacity;
    size_t count;
    T inlineBuffer[InlineCapacity];

    T* data()
    {
        return begin != end ? begin : inlineBuffer;
    }
};

// src: reasoned from the converted response headers
struct ResponseHeaders : FixedBuffer<char, 4000> {
    ResponseHeaders()
    {
        begin = 0;
        end = 0;
        heapCapacity = 0;
        inlineBuffer[0] = '\0';
        count = 1;
    }

    ~ResponseHeaders()
    {
        // Q14: preserve the logical end selection during cleanup.
        end = begin != end ? begin : end;
        count = 0;
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }
};

// src: reasoned from the lock and the captured allocator state
struct TransportContext {
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    void* allocatorState;
    unsigned __int64 : 64;
    void* activeAllocatorState;
    long allocatorInUse;
};

struct ElementNode;

// src: constructor symbol and allocator context argument
template <class T>
class CustomArrayAllocator {
public:
    explicit CustomArrayAllocator(TransportContext* context) : context(context) {}

private:
    TransportContext* context;
};

class HttpResponse;
extern void bnet_HttpResponse_dtor(HttpResponse* response);

// src: constructor symbol and response object lifetime
class HttpResponse {
public:
    HttpResponse(char* headers, unsigned char* body, size_t bodySize,
                 CustomArrayAllocator<ElementNode>& allocator);
    ~HttpResponse() { bnet_HttpResponse_dtor(this); }

private:
    // The constructor and destructor own the response representation.
    std::aligned_storage<7744, 8>::type responseStorage;
};

// src: reasoned from a response body pointer and length passed together
struct ResponseBodyView {
    ResponseBodyView(size_t size, unsigned char* data) : data(data), size(size) {}

    unsigned char* data;
    size_t size;
};

// src: reasoned from the returned object and its matching cleanup callback
struct RequestContinuation {
    void* request;
    void (*destroy)(void*);

    ~RequestContinuation()
    {
        if (destroy)
            destroy(request);
    }
};

// src: reasoned from the virtual response and failure dispatch
class RequestHandler {
public:
    virtual void Destroy();
    virtual void Start();
    virtual void Cancel();
    virtual RequestContinuation OnResponse(HttpResponse& response);
    virtual RequestContinuation OnFailure(__int64 error);
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void Destroy();
    virtual void StartRequest();
    virtual void FinishRequest();
    virtual void Cancel();
    virtual void OnError(const char* message);

private:
    __int64 requestError;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    RequestHandler* handler;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    bool ownsAllocator;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned int : 32;
    bool completed;
    long inProgress;
    long cancelled;
    unsigned long transportError;
    FixedBuffer<wchar_t, 2000> wideHeaders;
    FixedBuffer<unsigned char, 4096> body;
};

extern const char* bnet_WindowsToSDKError_GetError(unsigned long error);
extern TransportContext* bnet_HttpTransport_GetDataMapHeap();
extern bool bnet_HttpTransport_IsReady(WinHttpTransport* transport);
extern void bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize(ResponseHeaders* headers, size_t size);
extern void bnet_WinHttpTransport_AbortRequest(WinHttpTransport* transport);
extern void bnet_HttpTransport_LogResponse(WinHttpTransport* transport, HttpResponse& response, char* headers,
                          ResponseBodyView body);
extern void bnet_HttpTransport_OnCompleted(WinHttpTransport* transport, const RequestContinuation& continuation);

// src: reasoned from response dispatch and request completion
void WinHttpTransport::FinishRequest()
{
    if (_InterlockedOr(&cancelled, 0) != 0 || !bnet_HttpTransport_IsReady(this))
        return;

    if (!ownsAllocator) {
        ownsAllocator = _InterlockedExchange(&bnet_HttpTransport_GetDataMapHeap()->allocatorInUse, 1) == 0;
        if (ownsAllocator) {
            TransportContext* context = bnet_HttpTransport_GetDataMapHeap();
            context->activeAllocatorState = context->allocatorState;
        }
        if (!ownsAllocator)
            return;
    }

    if (transportError) {
        const char* message = bnet_WindowsToSDKError_GetError(transportError);
        OnError(message);
    }

    ResponseHeaders headers;
    if (wideHeaders.count) {
        const wchar_t* source = wideHeaders.data();
        if (source && *source) {
            int size = WideCharToMultiByte(CP_UTF8, 0, source, -1, 0, 0, 0, 0);
            if (size > 0) {
                bnet_impl_FixedVector_char_4000_1_bnet_impl_StdAllocator_char_resize(&headers, static_cast<size_t>(size));
                char* destination = headers.data();
                if (destination && !WideCharToMultiByte(CP_UTF8, 0, source, -1, destination, size, 0, 0)) {
                    unsigned long error = GetLastError();
                    if (!transportError && error) {
                        transportError = error;
                        bnet_WinHttpTransport_AbortRequest(this);
                    }
                }
            }
        }
    }

    CustomArrayAllocator<ElementNode> allocator(bnet_HttpTransport_GetDataMapHeap());
    HttpResponse response(headers.data(), body.data(), body.count, allocator);
    // Q14: Capture the headers and body length before forming the body view.
    char* utf8Headers = headers.data();
    const size_t bodySize = body.count;
    bnet_HttpTransport_LogResponse(this, response, utf8Headers, ResponseBodyView(bodySize, body.data()));

    __int64 errorState = _InterlockedOr64(&requestError, 0);
    if (errorState == 0) {
        RequestHandler& requestHandler = *handler;
        bnet_HttpTransport_OnCompleted(this, requestHandler.OnResponse(response));
    } else {
        RequestHandler& requestHandler = *handler;
        const __int64 error = _InterlockedOr64(&requestError, 0);
        bnet_HttpTransport_OnCompleted(this, requestHandler.OnFailure(error));
    }

    if (ownsAllocator) {
        _InterlockedExchange(&bnet_HttpTransport_GetDataMapHeap()->allocatorInUse, 0);
        ownsAllocator = false;
    }

    completed = true;
    _InterlockedExchange(&inProgress, 0);
}

}
}   // namespace ns_bnet_WinHttpTransport_DoPump

// @f4 0x1426b8120
namespace ns_bnet_WinHttpTransport_OnRequestError {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
template<class T> struct StringStorage {
    T *begin, *current, *limit;
    StringStorage() : begin(0), current(0), limit(0) {}
    ~StringStorage() {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            current = 0;
            limit = 0;
        }
    }
};
template<class T, unsigned N> struct FixedString : StringStorage<T> {
    size_t length;
    T buffer[N];
    FixedString() { clear(); }
    void clear() {
        length = 0;
        buffer[0] = 0;
        current = begin;
    }
    T *data() { return limit - begin ? begin : buffer; }
    operator const T *() const {
        const ptrdiff_t available = limit - begin;
        return available ? begin : buffer;
    }
};
struct ConvertedUrl : FixedString<char,128> { ConvertedUrl(const wchar_t *); };
typedef FixedString<char,160> ErrorMessage;
typedef FixedString<wchar_t,128> RequestUrl;

struct ResponseError {
    unsigned long long category;
    unsigned code;
};
struct RequestService {
    RequestUrl bnet_BaseHttpRequest_GetServerUrl();
    struct Methods {
        void (*operations[6])();
        void (*report)(RequestService *, const char *);
    } *methods;
};
struct RequestState {
    char requestData[0x40];
    unsigned requestId;
    RequestService *service;
    char transferState[0x38];
    volatile long retrying;
    unsigned char retryState[4];
    unsigned errorCode;
};
extern void bnet_WinHttpTransport_AbortRequest(RequestState *);
extern void *bnet_BaseHttpRequest_OnConnectionFailure(RequestService *, unsigned);
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int, const char *);
extern void bnet_WinHttpTransport_StartRequest(RequestState *);
extern size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t *);
extern void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(ConvertedUrl *, const wchar_t *, size_t);
extern void bnet_impl_detail_FixedString_format_160_1(ErrorMessage *, const char *, ...);
inline ConvertedUrl::ConvertedUrl(const wchar_t *text) {
    bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(this, text, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1);
}
static inline bool retryable(unsigned code) {
    switch (code) {
    case 12004:
    case 12015:
    case 12029:
    case 12030:
    case 12032: return true;
    default: return false;
    }
}
void bnet_WinHttpTransport_OnRequestError(RequestState *request, const ResponseError& error) {
    if (!_InterlockedOr(&request->retrying, 0) && error.category == 5 && retryable(error.code)) {
        bnet_WinHttpTransport_AbortRequest(request);
        if (!bnet_BaseHttpRequest_OnConnectionFailure(request->service, request->requestId)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 1 && bnet_Logger_s_maxDetail >= 1)
                bnet_Logger_Log_bnet_BdkNetworkLogT_char(1, "Failure in request, attempting retry");
            _InterlockedExchange(&request->retrying, 1);
            bnet_WinHttpTransport_StartRequest(request);
        }
        return;
    }
    ErrorMessage message;
    bnet_impl_detail_FixedString_format_160_1(&message, "Request failure to %s",
                  ConvertedUrl(request->service->bnet_BaseHttpRequest_GetServerUrl()).data());
    RequestService *service = request->service;
    service->methods->report(service, message.data());
    unsigned code = error.code;
    if (!request->errorCode && code) {
        request->errorCode = code;
        bnet_WinHttpTransport_AbortRequest(request);
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnRequestError
