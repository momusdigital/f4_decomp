// Functions of bnet/HttpResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <algorithm>
#include <cstring>
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <atomic>

// @f4 0x14260ea40
// Returns the 32-bit field at offset 4. Name unknown.
struct bnet_HttpResponse_GetStatusCode_Object
{
    unsigned int uiField00;  // 00
    unsigned int uiField04;  // 04
};

unsigned int bnet_HttpResponse_GetStatusCode(const bnet_HttpResponse_GetStatusCode_Object* apObject)
{
    return apObject->uiField04;
}

// @f4 0x142681c50
namespace ns_bnet_HttpResponse_ctor {
// Stand-in for bnet::DataMap; the shared symbol map binds its constructor name to 0x1426cd9f0.  // src: PC_PDB_2019 0x1426cd9f0
class Request
{
public:
    Request(const char* data, unsigned __int64 size, void* const& allocator);

    unsigned char m_data[0x17e0];
};

namespace bnet {

template <class T>
struct StdAllocator
{
};

namespace _impl {

namespace _detail {

// bnet::_impl::_detail::FixedString<char,512,0,0,bnet::_impl::StdAllocator<char>>  // src: PDB 1.10.155
template <class C, int N, int A, int B, class Alloc>
struct FixedString
{
    struct FakeVector
    {
        void* m_data;
    };

    FixedString()
    {
        m_length = 0;
        m_buffer[0] = '\0';
    }
    ~FixedString();

    FakeVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

}

template <int N, int A, int B, class Alloc>
struct FixedString : _detail::FixedString<char, N, A, B, Alloc>
{
};

}

struct ElementNode
{
};

template <class T>
class CustomArrayAllocator
{
};

// bnet::HttpResponse  // src: PDB 1.10.155
class HttpResponse
{
public:
    HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                 CustomArrayAllocator<ElementNode>& allocator);

    unsigned __int64 m_state;        // 0x00
    void* m_field08;                 // 0x08
    void* m_field10;                 // 0x10
    int m_status;                    // 0x18
    _impl::FixedString<512, 0, 0, StdAllocator<char> > m_message;  // 0x20
    void* m_field230;                // 0x230
    void* m_field238;                // 0x238
    void* m_field240;                // 0x240
    void* m_field248;                // 0x248
    unsigned char m_pad250[0x400];   // 0x250
    Request m_map;         // 0x650
    unsigned char* m_body;           // 0x1e30
    unsigned __int64 m_bodySize;     // 0x1e38
};

}

// bnet::HttpResponse::ParseResponseString(char*)  // src: PDB 1.10.155
void bnet_HttpResponse_ParseResponseString(void* self, char* statusLine);

// bnet::HttpResponse::HttpResponse(char*,uchar*,unsigned __int64,bnet::CustomArrayAllocator<bnet::ElementNode>&)  // src: PDB 1.10.155
bnet::HttpResponse::HttpResponse(char* statusLine, unsigned char* body, unsigned __int64 bodySize,
                                 bnet::CustomArrayAllocator<bnet::ElementNode>& allocator)
    : m_state(5),
      m_field08(nullptr),
      m_field10(nullptr),
      m_status(-1),
      m_field230(nullptr),
      m_field238(nullptr),
      m_field240(nullptr),
      m_field248(nullptr),
      m_map((const char*)body, bodySize, *(void* const*)&allocator)
{
    __nop();
    m_body = body;
    m_bodySize = bodySize;
    bnet_HttpResponse_ParseResponseString(this, statusLine);
}
}   // namespace ns_bnet_HttpResponse_ctor

// @f4 0x142682670
namespace ns_bnet_HttpResponse_GetCode {
struct Response
{
    char pad00[0x1790];
    char table[0x48];           // 0x1790
};

struct Client
{
    char pad00[0x18];
    uint32_t statusCode;        // 0x18
    char pad1c[0x650 - 0x1c];
    Response response;    // 0x650

    int bnet_HttpResponse_GetCode();
};

void bnet_DataMap_Initialize(Response* response);
int bnet_ElementNode_GetInteger(void* table, const char* key, uint32_t* out);

int Client::bnet_HttpResponse_GetCode()
{
    if (statusCode != 0xffffffff)
        return statusCode;
    uint32_t code = 0;
    uint32_t result = 0;
    Response* r = &response;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "platform.response.status_code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "platform.code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "status_code", &code) == 0)
        return code;
    bnet_DataMap_Initialize(r);
    if (bnet_ElementNode_GetInteger(r->table, "code", &code) == 0)
        result = code;
    return result;
}
}   // namespace ns_bnet_HttpResponse_GetCode

// @f4 0x142682760
extern "C" {
    void bnet_DataMap_Initialize(void* self);
}

void* bnet_HttpResponse_GetData(void* self) {
    void* rbx = (uint8_t*)self + 0x650;
    bnet_DataMap_Initialize(rbx);
    return (uint8_t*)rbx + 0x1790;
}

// @f4 0x142682790
namespace ns_bnet_HttpResponse_GetErrorMessage {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    uint8_t pad4[36];
    void* __restrict m28;
    uint8_t pad30[0x620];
    uint8_t pad651[0x178f];
    unsigned char m650;
    unsigned char m1de0;
    uint8_t pad1de1[0x4f];
    void* m1e30;
    void* m1e38;
    Object2* bnet_HttpResponse_GetErrorMessage(Object2* apData);
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

extern unsigned char str_platform_message[];
extern unsigned char str_message[];
void bnet_DataMap_Initialize(void*);
int bnet_ElementNode_GetString(void*, const char*, void*);

Object2* Object::bnet_HttpResponse_GetErrorMessage(Object2* apData)
{
    Object2* result = apData;
    void* value1 = this->m28;
    if (value1)
    {
        auto t1 = (uint8_t*)this;
        void* __restrict value2 = t1 + 0x30;
        result->m8 = value1;
        result->m0 = value2;
        return result;
    }

    Object3 value3;
    value3.m0 = 0;
    value3.m8 = 0;
    auto t2 = (uint8_t*)this;
    void* value4 = t2 + 1616u;
    void* value5 = (uint8_t*)this + 0x1de0;

    bnet_DataMap_Initialize(value4);
    int result2 = bnet_ElementNode_GetString(value5, (const char*)str_platform_message, &value3);
    if (result2 == 0)
    {
        (&result->m0)[0] = value3.m0;
        result->m8 = value3.m8;
        return result;
    }

    bnet_DataMap_Initialize(value4);
    int result3 = bnet_ElementNode_GetString(value5, (const char*)str_message, &value3);
    if (0 == result3)
    {
        result->m0 = (&value3.m0)[0];
        result->m8 = value3.m8;
        return result;
    }

    if (this->m0 > 2)
    {
        void* value10 = this->m1e30;
        void* value11 = this->m1e38;
        (&result->m0)[0] = value10;
        result->m8 = value11;
        return result;
    }

    result->m0 = 0;
    result->m8 = 0;
    return result;
}
}   // namespace ns_bnet_HttpResponse_GetErrorMessage

// @f4 0x142682c10
namespace ns_bnet_HttpResponse_GetHeaderValue {
// src: reasoned layout for a header name and its value.
struct HttpHeader
{
    const char* name;
    size_t nameLength;
    struct Value
    {
        const char* text;
        size_t length;
    } value;
};

// src: reasoned layout for a header table with inline storage.
struct HttpHeaderTable
{
    HttpHeader* allocated;
    HttpHeader* emptyBuffer;
    size_t capacity;
    size_t count;
    HttpHeader inlineHeaders[1];
};

// src: PDB 1.10.155, HttpResponse.
struct HttpResponse
{
    std::aligned_storage<0x230, 8>::type responseState;
    HttpHeaderTable headers;
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
int bnet_impl_StringUtil_Compare_char_uint64(const char* left, const char* right, size_t length);
bool bnet_BasicSubString_char_operator_eq_2(const HttpHeader* header, const char* name);

// src: PDB 1.10.155, bnet::HttpResponse::GetHeaderValue.
const HttpHeader::Value* bnet_HttpResponse_GetHeaderValue(const HttpResponse* response, const char* name)
{
    const HttpHeaderTable& headers = response->headers;
    const HttpHeader* first = headers.allocated;
    const HttpHeader* last = first != headers.emptyBuffer
        ? first + headers.count
        : headers.inlineHeaders + headers.count;
    if (first == headers.emptyBuffer)
        first = headers.inlineHeaders;

    ptrdiff_t remaining = last - first;
    while (remaining > 0)
    {
        const ptrdiff_t half = remaining / 2;
        const HttpHeader* middle = first + half;
        const size_t nameLength = bnet_impl_StringUtil_CodePointLength_char(name);
        const size_t middleLength = middle->nameLength;
        const size_t& commonLength = nameLength < middleLength ? nameLength : middleLength;
        int order = bnet_impl_StringUtil_Compare_char_uint64(middle->name, name, commonLength);
        if (order == 0 && middle->nameLength != nameLength)
            order = middle->nameLength > nameLength ? 1 : -1;

        if ((static_cast<unsigned int>(order) >> 31) != 0)
        {
            first = middle + 1;
            remaining -= half + 1;
        }
        else
        {
            remaining = half;
        }
    }

    last = headers.allocated != headers.emptyBuffer
        ? headers.allocated + headers.count
        : headers.inlineHeaders + headers.count;
    if (first != last && bnet_BasicSubString_char_operator_eq_2(first, name))
        return &first->value;
    return nullptr;
}
}   // namespace ns_bnet_HttpResponse_GetHeaderValue

// @f4 0x142682e30
namespace ns_bnet_HttpResponse_HasError {
struct Object {
    int32_t kind;      // 00
    char pad04[0x14];
    int32_t value;     // 18
};

// False only for kind 1 with a value above -101.
bool bnet_HttpResponse_HasError(Object* object)
{
    if (object->kind == 1 && object->value > -101) {
        return false;
    }
    return true;
}
}   // namespace ns_bnet_HttpResponse_HasError

// @f4 0x142682e60
bool __cdecl bnet_BasicSubString_char_operator_lt_2(const void* value, const wchar_t* text);

// src: reasoned tail-call wrapper for the wide-string match at 0x142682210
bool __cdecl CompareWithWideStringThunk(const void* value, const wchar_t* text)
{
    return bnet_BasicSubString_char_operator_lt_2(value, text);
}

// @f4 0x142682f20
namespace ns_bnet_HttpResponse_OnHeaderParseError {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int severity, const char* format, ...);
void bnet_impl_detail_FixedString_Append_char_512(void* destination, const char* text);

struct HttpResponseHolder {
    int64_t unk00;
    int64_t unk08;
    int8_t unk10;
};

struct HttpResponseError {
    int64_t unk00;
    int64_t unk08;
    int64_t unk10;
    int32_t status;
    int32_t unk1c;
    HttpResponseHolder holder;
};

void bnet_HttpResponse_OnHeaderParseError(HttpResponseError* response, const char* text)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5)
    {
        if (bnet_Logger_s_maxDetail >= 1)
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Header Parse Error: Dump: %s", text);
        else
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Header Parse Error");
    }

    HttpResponseHolder* holder = &response->holder;
    response->status = -102;
    holder->unk08 = 0;
    holder->unk10 = 0;
    bnet_impl_detail_FixedString_Append_char_512(holder, text);
}
}   // namespace ns_bnet_HttpResponse_OnHeaderParseError

// @f4 0x142682fa0
namespace ns_bnet_HttpResponse_OnStatusParseError {
extern "C" {
    extern void* bnet_Logger_s_logFct;
    extern int bnet_Logger_s_minSeverity;
    extern int bnet_Logger_s_maxDetail;
    void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message, ...);
    void bnet_impl_detail_FixedString_Append_char_512(void* header, void* data);
}

struct HttpResponseHeader
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010;
};

struct HttpResponse
{
    uint8_t unknown000[0x18];
    int32_t unknown018;
    uint8_t unknown01c[0x4];
    HttpResponseHeader unknown020;
};

void bnet_HttpResponse_OnStatusParseError(HttpResponse* object, void* data)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5)
    {
        if (bnet_Logger_s_maxDetail >= 1)
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Status Parse Error: Dump: %s", data);
        else
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Status Parse Error");
    }
    HttpResponseHeader* header = &object->unknown020;
    object->unknown018 = -101;
    header->unknown008 = 0;
    header->unknown010 = 0;
    bnet_impl_detail_FixedString_Append_char_512(header, data);
}
}   // namespace ns_bnet_HttpResponse_OnStatusParseError

// @f4 0x142683350
namespace ns_bnet_HttpResponse_ParseHttpStatusAndReason {
struct HttpStatusLine
{
    uint32_t statusClass;
    int32_t statusCode;
    const char* reasonText;
    size_t reasonLength;
};

const char* bnet_impl_StringUtil_FindChar_char(const char* text, char character);
const char* bnet_impl_StringUtil_FindString_2(const char* text, const char* fragment);
void bnet_HttpResponse_OnStatusParseError(HttpStatusLine* status, const char* line);
void bnet_HttpResponse_SetStatusCategory(HttpStatusLine* status, char firstDigit);

const char* bnet_HttpResponse_ParseHttpStatusAndReason(HttpStatusLine* status, const char* line)
{
    const char* codeStart = bnet_impl_StringUtil_FindChar_char(line, ' ');
    if (!codeStart)
    {
        bnet_HttpResponse_OnStatusParseError(status, line);
        return 0;
    }

    ++codeStart;
    const char* reasonStart = bnet_impl_StringUtil_FindChar_char(codeStart, ' ');
    if (!reasonStart || reasonStart - codeStart != 3)
    {
        bnet_HttpResponse_OnStatusParseError(status, line);
        return 0;
    }

    ++reasonStart;
    const char* lineEnd = bnet_impl_StringUtil_FindString_2(reasonStart, "\r\n");
    if (!lineEnd)
    {
        bnet_HttpResponse_OnStatusParseError(status, line);
        return 0;
    }

    char code[4];
    memcpy(code, codeStart, 3);
    code[3] = '\0';
    status->statusCode = atoi(code);
    bnet_HttpResponse_SetStatusCategory(status, code[0]);
    status->reasonText = reasonStart;
    status->reasonLength = lineEnd - reasonStart;
    return lineEnd + 2;
}
}   // namespace ns_bnet_HttpResponse_ParseHttpStatusAndReason

// @f4 0x142683450
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t, const char*, ...);
extern "C" size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void*, const char*, size_t);
extern "C" char* bnet_impl_StringUtil_FindString_2(const char*, const char*);
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare_uint64(const char*, const char*, size_t);

const char* bnet_HttpResponse_ParseHttpStatusAndReason(uint64_t*, const char*);
void bnet_HttpResponse_ParseHeaders(uint64_t*, const char*);

static inline void assign_str(uint64_t* dst, const char* s)
{
    dst[1] = 0;
    *(uint8_t*)(dst + 2) = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dst, s, bnet_impl_StringUtil_CodePointLength_char(s));
}

void bnet_HttpResponse_ParseResponseString(uint64_t* self, const char* apResponse)
{
    if (apResponse == 0)
    {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5)
        {
            if (bnet_Logger_s_maxDetail >= 1)
            {
                bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Status Parse Error: Dump: %s", "(null)");
            }
            else
            {
                bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "HttpResponse: Status Parse Error");
            }
        }
        *(uint32_t*)(self + 3) = 0xffffff9b;
        assign_str(self + 4, "(null)");
        return;
    }

    char* crlf = bnet_impl_StringUtil_FindString_2(apResponse, "\r\n");
    if (crlf != 0 && bnet_impl_StringUtil_AsciiCaseCompare_uint64(crlf, "\r\n\r\nhttp", 8) == 0)
    {
        apResponse = bnet_HttpResponse_ParseHttpStatusAndReason(self, apResponse);
        if (*(int32_t*)((uint8_t*)self + 4) != 200)
        {
            return;
        }
        *self = 5;
        apResponse += 2;
        self[1] = 0;
        self[2] = 0;
    }

    const char* body = bnet_HttpResponse_ParseHttpStatusAndReason(self, apResponse);
    bnet_HttpResponse_ParseHeaders(self, body);
}

// @f4 0x1426835a0
void bnet_HttpResponse_SetStatusCategory(int* result, char code)
{
    switch (code)
    {
    case '1': *result = 0; break;
    case '2': *result = 1; break;
    case '3': *result = 2; break;
    case '4': *result = 3; break;
    case '5': *result = 4; break;
    default:  *result = 5; break;
    }
}

// @f4 0x1426b6c30
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* pBlock);
void bnet_impl_Array_dtor_ElementNode(void* pObject);

struct ChannelSet
{
    void* pFirst;

    ~ChannelSet() { bnet_impl_Array_dtor_ElementNode(this); }
};

struct BlockArray
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~BlockArray()
    {
        if (pBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct PendingList
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t ulCount;

    ~PendingList()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        ulCount = 0;
        if (pBegin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacity = 0;
        }
    }
};

struct ChannelBlock
{
    BlockArray kBlocks;
    uint8_t ucData[0x17b8 - sizeof(BlockArray)];
    ChannelSet kChannels;
};

class bnet_HttpResponse_dtor
{
public:
    ~bnet_HttpResponse_dtor();

    uint8_t ucHeader[0x230];
    PendingList kPending;
    uint8_t ucMiddle[0x650 - 0x230 - sizeof(PendingList)];
    ChannelBlock kBlock;
};

bnet_HttpResponse_dtor::~bnet_HttpResponse_dtor()
{
}
