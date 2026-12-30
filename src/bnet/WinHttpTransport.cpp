// Functions of bnet/WinHttpTransport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>

// @f4 0x1426b69f0
namespace ns_bnet_WinHttpTransport_ctor {
struct OptionalTimeout
{
    int64_t duration;
    uint8_t hasValue;

    ~OptionalTimeout()
    {
        if (hasValue != 0)
            hasValue = 0;
    }
};

struct OptionalRaw
{
    int64_t duration;
    uint8_t hasValue;
};

extern char bnet_WinHttpTransport_vftable_Job[];
extern char bnet_WinHttpTransport_vftable_Observable[];

void bnet_HttpTransport_ctor(void*, void*, void*, void*);

void* bnet_WinHttpTransport_ctor(void* self, void* request, void* onOperationCompleted, OptionalTimeout timeout)
{
    OptionalRaw accum;
    accum.hasValue = timeout.hasValue;
    if (accum.hasValue != 0)
        accum.duration = timeout.duration;

    bnet_HttpTransport_ctor(self, request, onOperationCompleted, &accum);

    ((void**)self)[0] = &bnet_WinHttpTransport_vftable_Job;
    *(void**)((uint8_t*)self + 0x18) = &bnet_WinHttpTransport_vftable_Observable;

    int zero = 0;
    *(uint64_t*)((uint8_t*)self + 0x78) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x80), zero);
    *((uint8_t*)self + 0x84) = 0;
    _InterlockedExchange((long*)((uint8_t*)self + 0x88), zero);
    _InterlockedExchange((long*)((uint8_t*)self + 0x8c), zero);
    *(uint32_t*)((uint8_t*)self + 0x90) = 0;
    *(uint64_t*)((uint8_t*)self + 0x98) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)self + 0xa8) = 0;
    *(uint64_t*)((uint8_t*)self + 0xb0) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1058) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1060) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1068) = 0;
    *(uint64_t*)((uint8_t*)self + 0x1070) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3018) = 0;
    *(uint64_t*)((uint8_t*)self + 0x3020) = 0xa2;
    *(uint32_t*)((uint8_t*)self + 0x3028) = 0xffffffff;

    return self;
}
}   // namespace ns_bnet_WinHttpTransport_ctor

// @f4 0x1426b6d90
namespace ns_bnet_WinHttpTransport_dtor {
extern char bnet_WinHttpTransport_vftable_Job[],bnet_WinHttpTransport_vftable_Observable[];
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_HttpTransport_dtor(void*);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
struct OperationView {void* vtable; unsigned __int64 field08,field10,field18,field20;};
struct HttpStorage {void* vtable;unsigned __int64 field08,field10;OperationView operation;unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; ~HttpStorage(){bnet_HttpTransport_dtor(this);}};
struct ByteBuffer {char* begin;char* end;char* capacity;unsigned __int64 count;~ByteBuffer(){if(begin!=end)end=begin;count=0;if(begin){bnet_impl_detail_ToValue_ctor_helper_address(begin);begin=0;end=0;capacity=0;}}};
class bnet_WinHttpTransport_dtor:public HttpStorage {public:ByteBuffer incoming;char transferBuffer[4000];ByteBuffer outgoing;~bnet_WinHttpTransport_dtor();};
// src: RTTI WinHttpTransport destructor, 0x1426b6d90
bnet_WinHttpTransport_dtor::~bnet_WinHttpTransport_dtor(){vtable=bnet_WinHttpTransport_vftable_Job;operation.vtable=bnet_WinHttpTransport_vftable_Observable;bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(&operation);}
}   // namespace ns_bnet_WinHttpTransport_dtor

// @f4 0x1426b6f30
namespace ns_bnet_WinHttpTransport_AbortRequest {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    volatile long flag80;
    uint8_t unk84[0x8];
    volatile long flag8c;
    uint32_t err90;
};

extern "C" void bnet_WinHttpTransport_AbortRequest(Cls* self)
{
    if (self->handle == nullptr) {
        return;
    }
    long prev = _InterlockedExchange(&self->flag80, 1);
    if (prev != 0) {
        return;
    }
    if (WinHttpCloseHandle(self->handle)) {
        return;
    }
    uint32_t err = GetLastError();
    if (self->err90 == 0 && err != 0) {
        self->err90 = err;
        bnet_WinHttpTransport_AbortRequest(self);
    }
    _InterlockedExchange(&self->flag8c, 0);
}
}   // namespace ns_bnet_WinHttpTransport_AbortRequest

// @f4 0x1426b7120
namespace ns_bnet_WinHttpTransport_AddHeaders {
struct HttpHeader { char data[0x2040]; };

struct HeaderList {
    HttpHeader* heapData;
    HttpHeader* heapEnd;
    unsigned long long pad10;
    unsigned long long count;
    HttpHeader inlineData[1];

    HttpHeader* begin() { return heapData != heapEnd ? heapData : inlineData; }
    HttpHeader* end() { return heapData != heapEnd ? heapData + count : inlineData + count; }
};

struct Request {
    char pad[0x1198];
    HeaderList headers;
};

struct WinHttpTransport {
    char pad[0x48];
    Request* request;
};

bool WinHttpTransport_AddHeader(WinHttpTransport* transport, const HttpHeader* header);

bool bnet_WinHttpTransport_AddHeaders(WinHttpTransport* transport)
{
    HeaderList* list = &transport->request->headers;
    HttpHeader* it = list->begin();
    HttpHeader* end = list->end();
    for (; it != end; ++it) {
        if (!WinHttpTransport_AddHeader(transport, it))
            return false;
    }
    return true;
}
}   // namespace ns_bnet_WinHttpTransport_AddHeaders

// @f4 0x1426b7520
namespace ns_bnet_WinHttpTransport_DoAbort {
extern "C" void* imp_WinHttpCloseHandle;
extern "C" void* imp_GetLastError;
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    volatile long unk80;
    uint8_t unk84[8];
    volatile long unk8c;
    uint32_t unk90;
};

extern "C" void bnet_WinHttpTransport_DoAbort(Cls* self)
{
    if (self->handle != nullptr) {
        long old = _InterlockedExchange(&self->unk80, 1);
        if (old == 0) {
            typedef int(__stdcall* CloseFn)(void*);
            int ok = reinterpret_cast<CloseFn>(imp_WinHttpCloseHandle)(self->handle);
            if (ok != 0) {
                return;
                _InterlockedExchange(&self->unk8c, 0);
            }
            typedef uint32_t(__stdcall* ErrFn)();
            uint32_t err = reinterpret_cast<ErrFn>(imp_GetLastError)();
            if (self->unk90 == 0 && err != 0) {
                self->unk90 = err;
                bnet_WinHttpTransport_AbortRequest(self);
            }
            _InterlockedExchange(&self->unk8c, 0);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_DoAbort

// @f4 0x1426b7580
uint32_t bnet_WinHttpTransport_DoIsCompleted(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x84);
}

// @f4 0x1426b7900
namespace ns_bnet_WinHttpTransport_DoStart {
namespace bnet {

// src: RTTI
class BaseHttpRequest {
public:
    virtual void UnmappedVirtual0();
    virtual void UnmappedVirtual1();
    virtual void UnmappedVirtual2();
    virtual void UnmappedVirtual3();
    virtual void UnmappedVirtual4();
    virtual const char* GetSetupErrorDetails(int first, int second); // src: setup error message
    virtual void UnmappedVirtual6();
    virtual void UnmappedVirtual7();
    virtual void UnmappedVirtual8();
    virtual void UnmappedVirtual9();
    virtual void UnmappedVirtual10();
    virtual const wchar_t* GetRequestTarget(); // src: setup error message

    // Unmapped request state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    int method; // src: request label lookup
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void UnmappedVirtual0();
    virtual void StartRequest(); // src: checks setup status before dispatching the request

private:
    int64_t setupError; // src: setup error message
    // Unmapped transport state.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    int64_t dispatchStatus; // src: status saved before dispatch
    uint64_t : 64;
    BaseHttpRequest* request; // src: setup error message
};

} // namespace bnet

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const wchar_t* const bnet_BaseHttpRequest_METHOD_STR[];

void bnet_HttpTransport_DoStart(bnet::WinHttpTransport* transport);
void bnet_WinHttpTransport_StartRequest(bnet::WinHttpTransport* transport);
const char* bnet_ToString_BNetError(int64_t error);
void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* format, ...);

void bnet::WinHttpTransport::StartRequest()
{
    bnet_HttpTransport_DoStart(this);
    if (_InterlockedOr64(&setupError, 0) != 0) {
        if (!bnet_Logger_s_logFct || bnet_Logger_s_minSeverity > 1 || bnet_Logger_s_maxDetail < 0) {
            return;
        }
        BaseHttpRequest* currentRequest = request;
        const wchar_t* methodName = bnet_BaseHttpRequest_METHOD_STR[currentRequest->method];
        const int64_t error = _InterlockedOr64(&setupError, 0);
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(1, "Setup error %s in request [%ls %ls]: %s",
                      bnet_ToString_BNetError(error), methodName,
                      currentRequest->GetRequestTarget(),
                      currentRequest->GetSetupErrorDetails(0, 0));
    } else {
        dispatchStatus = _InterlockedOr64(&setupError, 0);
        bnet_WinHttpTransport_StartRequest(this);
    }
}
}   // namespace ns_bnet_WinHttpTransport_DoStart

// @f4 0x1426b7a40
namespace ns_bnet_WinHttpTransport_GetChunk {
class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual char* Base();  // slot 9
};
struct Object {
    char pad00[0x48];
    Source* source;  // 48
};

// Address of 32 KB page index in the source's memory.
char* bnet_WinHttpTransport_GetChunk(Object* object, size_t index)
{
    return object->source->Base() + (index << 15);
}
}   // namespace ns_bnet_WinHttpTransport_GetChunk

// @f4 0x1426b7a60
namespace ns_bnet_WinHttpTransport_GetChunkCount {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050();
};

struct Container
{
    uint8_t unknown000[0x48];
    Object* object;
};

uint64_t bnet_WinHttpTransport_GetChunkCount(Container* container)
{
    Object* object = container->object;
    uint64_t flags = object->unknown050();
    uint64_t above = (flags & 0x7fff) > 0;
    uint64_t value = object->unknown050();
    return (value >> 0xf) + above;
}
}   // namespace ns_bnet_WinHttpTransport_GetChunkCount

// @f4 0x1426b7aa0
namespace ns_bnet_WinHttpTransport_GetChunkSize {
// Where the data comes from; its eleventh virtual function reports the total size in bytes.
class DataSource {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual uint64_t GetSize() throw();
};

// The number of 0x8000-byte blocks needed for everything in the source.
static uint64_t CountBlocks(DataSource* source) throw()
{
    return (source->GetSize() >> 15) + ((source->GetSize() & 0x7FFF) > 0 ? 1 : 0);
}

struct BlockReader {
    uint32_t bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    DataSource* source;
};

// The size of the given block: nothing past the end, what is left over for the last block, a full block otherwise.
uint32_t BlockReader::bnet_WinHttpTransport_GetChunkSize(uint64_t block) throw()
{
    uint64_t count = CountBlocks(source);
    if (block >= count) {
        return 0;
    }
    if (block == count - 1) {
        uint32_t rest = static_cast<uint32_t>(source->GetSize()) & 0x7FFF;
        if (rest == 0) {
            rest = 0x8000;
        }
        return rest;
    }
    return 0x8000;
}
}   // namespace ns_bnet_WinHttpTransport_GetChunkSize

// @f4 0x1426b7b90
template <class T>
inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }

class Provider
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual uint64_t GetValue();    // slot 10 (+0x50)
};

class Transport
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsDone();          // slot 5 (+0x28)
};

class Secondary
{
public:
    float bnet_WinHttpTransport_GetProgress();

    char pad00[0x30];
    Provider* provider;   // 0x30
    char pad38[0x2fc8];
    uint64_t counter;               // 0x3000
};

float Secondary::bnet_WinHttpTransport_GetProgress()
{
    Transport* primary = (Transport*)((char*)this - 0x18);
    float result = 0.0f;
    if (primary->IsDone())
        result = 1.0f;
    else if (provider->GetValue())
    {
        uint64_t c = counter;
        float maxRatio = 0.99f;
        float ratio = (float)c / (float)provider->GetValue();
        result = Min(ratio, maxRatio);
    }
    return result;
}

// @f4 0x1426b7e40
namespace ns_bnet_WinHttpTransport_OnDataAvailable {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

// bnet-style fixed string: std::vector<char> storage + length + inline buffer (see work/0x14268e6f0)
class FixedString
{
public:
    void bnet_impl_FixedVector_resize_uchar_8096(size_t len);     // Resize
    char* data() { return m_data.empty() ? m_buffer : &m_data[0]; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct HttpRequest
{
    char pad0[0x78];
    void* request;                      // 0x78
    char pad80[0x90 - 0x80];
    uint32_t error;                     // 0x90
    char pad94[0x1058 - 0x94];
    FixedString response;     // 0x1058

    void bnet_WinHttpTransport_AbortRequest();               // finish
    void bnet_WinHttpTransport_OnDataAvailable(uint32_t count);
};

void HttpRequest::bnet_WinHttpTransport_OnDataAvailable(uint32_t count)
{
    if (count == 0)
    {
        bnet_WinHttpTransport_AbortRequest();
        return;
    }
    size_t offset = response.length();
    response.bnet_impl_FixedVector_resize_uchar_8096(offset + count);
    if (!WinHttpReadData(request, response.data() + offset, count, 0))
    {
        unsigned long err = GetLastError();
        if (error == 0 && err != 0)
        {
            error = err;
            bnet_WinHttpTransport_AbortRequest();
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnDataAvailable

// @f4 0x1426b7f00
namespace ns_bnet_WinHttpTransport_OnHeadersAvailable {
// bnet::impl::Vector<uchar, StdAllocator<uchar>>: begin, end, capacity end.
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;

    void _Reserve(uint64_t uiCount);
};

// Byte buffer: inline storage while the vector is empty, the vector after it grows (guessed layout).
struct ByteVector : uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint64_t uiSize;
    uint8_t aInline[0xFA0];     // bnet_impl_FixedVector_resize_uchar_4000 switches to the vector above 0xFA0 bytes
};

// Http request wrapper (guessed name); only the fields this function touches are named.
struct HttpRequest {
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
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
    HINTERNET hRequest;
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint32_t uiError;
    uint32_t uiUnknown94;       // meaning unknown
    ByteVector kHeaders;
};

void bnet_WinHttpTransport_AbortRequest(HttpRequest* pRequest);
void bnet_impl_FixedVector_resize_uchar_4000(ByteVector* pVector, uint64_t uiLength);

// src: reasoned: the WinHttp status callback calls it for WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE (0x20000)
void HttpRequest_OnHeadersAvailable(HttpRequest* pRequest)
{
    ByteVector* pBuffer = &pRequest->kHeaders;

    // Clear the header buffer, then append one zero byte.
    uint8_t* pBegin = pBuffer->pBegin;
    if (pBegin != pBuffer->pEnd)
        pBuffer->pEnd = pBegin;
    uint8_t* pEnd = pBuffer->pEnd;
    pBuffer->uiSize = 0;
    uint8_t ucValue = 0;

    if (pBegin != pEnd) {
        uint8_t* pValue = &ucValue;
        if (pValue >= pEnd || pBegin > pValue) {
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = ucValue;
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        } else {
            // The value lives inside the vector: keep its offset across a reallocation.
            ptrdiff_t iOffset = pValue - pBegin;
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = *(pBuffer->pBegin + iOffset);
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        }
    } else {
        uint8_t* pDest = pBuffer->aInline;
        if (pDest)
            *pDest = ucValue;
        ++pBuffer->uiSize;
    }

    DWORD uiLength = 0;
    WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, WINHTTP_NO_OUTPUT_BUFFER, &uiLength, WINHTTP_NO_HEADER_INDEX);
    DWORD uiLastError = GetLastError();
    if (uiLastError != ERROR_INSUFFICIENT_BUFFER && pRequest->uiError == 0 && uiLastError != 0) {
        pRequest->uiError = uiLastError;
        bnet_WinHttpTransport_AbortRequest(pRequest);
    }

    if (uiLength != 0) {
        bnet_impl_FixedVector_resize_uchar_4000(pBuffer, uiLength);
        uint8_t* pData = pBuffer->pBegin;
        if (pData == pBuffer->pEnd)
            pData = pBuffer->aInline;
        if (pData) {
            if (!WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, pData, &uiLength, WINHTTP_NO_HEADER_INDEX)) {
                DWORD uiQueryError = GetLastError();
                if (pRequest->uiError == 0 && uiQueryError != 0) {
                    pRequest->uiError = uiQueryError;
                    bnet_WinHttpTransport_AbortRequest(pRequest);
                }
            }
        }
    }

    if (!WinHttpQueryDataAvailable(pRequest->hRequest, 0)) {
        DWORD uiDataError = GetLastError();
        if (pRequest->uiError == 0 && uiDataError != 0) {
            pRequest->uiError = uiDataError;
            bnet_WinHttpTransport_AbortRequest(pRequest);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnHeadersAvailable

// @f4 0x1426b80d0
namespace ns_bnet_WinHttpTransport_OnReadComplete {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* handle, uint32_t* available);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" void bnet_WinHttpTransport_AbortRequest(void* self);

struct Cls {
    uint8_t unk00[0x78];
    void* handle;
    uint8_t unk80[0x10];
    uint32_t lastError;
};

extern "C" void bnet_WinHttpTransport_OnReadComplete(Cls* self)
{
    if (WinHttpQueryDataAvailable(self->handle, nullptr) == 0) {
        uint32_t err = GetLastError();
        if (self->lastError == 0 && err != 0) {
            self->lastError = err;
            bnet_WinHttpTransport_AbortRequest(self);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnReadComplete

// @f4 0x1426b8330
namespace ns_bnet_WinHttpTransport_OnSendRequestComplete {
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(void* request, void* reserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct Request {
    char pad00[0x78];
    void* handle;     // 78
    char pad80[0x10];
    uint32_t error;   // 90
};
void bnet_WinHttpTransport_AbortRequest(Request* request);

// Starts receiving the response; on a first failure records the error and reports it (bnet_WinHttpTransport_AbortRequest).
void bnet_WinHttpTransport_OnSendRequestComplete(Request* request)
{
    if (!WinHttpReceiveResponse(request->handle, 0)) {
        unsigned long error = GetLastError();
        if (!request->error && error) {
            request->error = error;
            bnet_WinHttpTransport_AbortRequest(request);
        }
    }
}
}   // namespace ns_bnet_WinHttpTransport_OnSendRequestComplete

// @f4 0x1426b8c30
namespace ns_bnet_WinHttpTransport_StatusCallback {
struct Req {
    char pad_00[0x78];
    void* m_handle;
    volatile long m_lock;
    char pad_84[8];
    volatile long m_error;
    char pad_90[0x2f88];
    long long m_total;
    char pad_3020[8];
    long m_received;
};

extern "C" long long bnet_WinHttpTransport_GetChunkSize(Req*, long long);
extern "C" void bnet_WinHttpTransport_OnDataAvailable(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnHeadersAvailable(Req*);
extern "C" void bnet_WinHttpTransport_OnReadComplete(Req*, unsigned int);
extern "C" void bnet_WinHttpTransport_OnRequestError(Req*, void*);
extern "C" void bnet_WinHttpTransport_OnSendRequestComplete(Req*);
extern "C" bool bnet_WinHttpTransport_WriteNextChunk(Req*);

// WinHTTP status callback for an HTTP request: dispatches each status to its handler.
extern "C" void bnet_WinHttpTransport_StatusCallback(void*, Req* request,
                               unsigned int status, void* info,
                               unsigned int infoLength)
{
    if (!request)
        return;

    if (_InterlockedOr(&request->m_lock, 0) != 0 && status != 0x800 && status != 0x200000)
        return;

    switch (status) {
    case 0x40000: bnet_WinHttpTransport_OnDataAvailable(request, *(unsigned int*)info); return;
    case 0x20000: bnet_WinHttpTransport_OnHeadersAvailable(request); return;
    case 0x800:
        if (*(void**)info == request->m_handle) {
            _InterlockedExchange(&request->m_error, 0);
            request->m_handle = 0;
        }
        return;
    case 0x80000: bnet_WinHttpTransport_OnReadComplete(request, infoLength); return;
    case 0x100000:
        request->m_total += bnet_WinHttpTransport_GetChunkSize(request, request->m_received);
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    case 0x200000: bnet_WinHttpTransport_OnRequestError(request, info); return;
    case 0x400000:
        if (!bnet_WinHttpTransport_WriteNextChunk(request)) bnet_WinHttpTransport_OnSendRequestComplete(request);
        return;
    default: return;
    }
}
}   // namespace ns_bnet_WinHttpTransport_StatusCallback

// @f4 0x1426b8d60
namespace ns_bnet_WinHttpTransport_WriteNextChunk {
typedef void* HINTERNET;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) int __stdcall WinHttpWriteData(HINTERNET hRequest, const void* lpBuffer, DWORD dwNumberOfBytesToWrite, DWORD* lpdwNumberOfBytesWritten);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);

// A request body: its bytes and their count, sent in chunks of 32 KB.
class RequestBody {
public:
    virtual ~RequestBody();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual const unsigned char* GetData();     // 0x48
    const unsigned char* GetChunk(unsigned __int64 auiChunk) { return GetData() + (auiChunk << 15); }
    virtual unsigned __int64 GetSize();         // 0x50

    unsigned __int64 GetChunkCount() { return (GetSize() >> 15) + ((GetSize() & 0x7fff) > 0 ? 1 : 0); }
};

// The WinHTTP transport of a request.
class HttpTransport {
public:
    bool bnet_WinHttpTransport_WriteNextChunk();   // writes the next chunk of the body
    void bnet_WinHttpTransport_AbortRequest();   // reports the transport error

    unsigned char acHeader[0x48];
    RequestBody* pBody;      // 0x48
    unsigned char acData050[0x28];
    HINTERNET hRequest;                // 0x78
    unsigned char acData080[0x10];
    DWORD dwError;                     // 0x90
    unsigned char acData094[0x3028 - 0x94];
    int iChunk;                        // 0x3028
};

// src: reasoned name 0x1426b8d60: sends the next 32 KB chunk of the request body; false when all are sent.
bool HttpTransport::bnet_WinHttpTransport_WriteNextChunk()
{
    ++iChunk;
    if (iChunk >= static_cast<int>(pBody->GetChunkCount()))
        return false;
    const unsigned __int64 uiChunk = iChunk;
    unsigned __int64 uiSize = 0;
    const unsigned __int64 uiCount = pBody->GetChunkCount();
    if (uiChunk < uiCount) {
        if (uiChunk == uiCount - 1) {
            uiSize = pBody->GetSize() & 0x7fff;
            uiSize = uiSize == 0 ? 0x8000 : uiSize;
        } else {
            uiSize = 0x8000;
        }
    }
    if (!WinHttpWriteData(hRequest, pBody->GetChunk(uiChunk), static_cast<DWORD>(uiSize), 0)) {
        const DWORD dwLastError = GetLastError();
        if (dwError == 0 && dwLastError != 0) {
            dwError = dwLastError;
            bnet_WinHttpTransport_AbortRequest();
        }
    }
    return true;
}
}   // namespace ns_bnet_WinHttpTransport_WriteNextChunk
