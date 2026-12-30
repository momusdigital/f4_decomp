// Functions of bnet/BaseHttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <emmintrin.h>
#include <stdlib.h>
#include <intrin.h>
#include <string.h>

// @f4 0x142607f90
namespace ns_bnet_BaseHttpRequest_AddHeader {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(&b1->s0, pKey);

    Entry2040* b2 = self->ring.Back();
    bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(&b2->s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader

// @f4 0x142627830
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_17_char {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) bnet_impl_detail_ToValue_ctor_helper(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void bnet_impl_FixedVector_push_back_NetString(ElementStack* pStack, Element* pElement);
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(TextBuffer* pBuffer, const char* pText);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* pText);
void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        bnet_impl_FixedVector_push_back_NetString(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&pTop->kValue, pText, bnet_impl_StringUtil_CodePointLength_char(pText) + 1);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_17_char

// @f4 0x142627990
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_11_char {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) bnet_impl_detail_ToValue_ctor_helper(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void bnet_impl_FixedVector_push_back_NetString(ElementStack* pStack, Element* pElement);
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(TextBuffer* pBuffer, const char* pText);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* pText);
void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader_wchar_t_11_char(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader_wchar_t_11_char(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        bnet_impl_FixedVector_push_back_NetString(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&pTop->kValue, pText, bnet_impl_StringUtil_CodePointLength_char(pText) + 1);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_11_char

// @f4 0x14267d500
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_char {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const char* src) throw(...);
    size_t bnet_impl_StringUtil_CodePointLength_char(const char* s) throw(...);
    void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&b1->s0, k);

    Entry2040* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = bnet_impl_StringUtil_CodePointLength_char(v);
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&b2->s1, v, len + 1);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_char

// @f4 0x14267d660
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_char_2 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const char* src) throw(...);
    size_t bnet_impl_StringUtil_CodePointLength_char(const char* s) throw(...);
    void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* dst, const char* src, size_t len) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const char* const* pKey, const char* const* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    const char* k = *pKey;
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&b1->s0, k);

    Entry2040* b2 = self->ring.Back();
    const char* v = *pVal;
    size_t len = bnet_impl_StringUtil_CodePointLength_char(v);
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&b2->s1, v, len + 1);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_char_2

// @f4 0x14267d7c0
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_wchar_t {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* const* pKey, const void* const* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    BNetBuf* s0 = &self->ring.Back()->s0;
    const void* k = *pKey;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(s0, k);

    Entry2040* e = self->ring.Back();
    const void* v = *pVal;
    BNetBuf* s1 = &e->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(s1, v);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_wchar_t

// @f4 0x14267ea30
extern "C" {
extern int bnet_GSP_API_KEY_HEADER;
extern int bnet_PROFANITY_FILTER_KEY_HEADER;

void* bnet_GlobalInfo_GetProduct(void* source);
void bnet_Product_ctor(uint8_t* destination, void* source);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* owner, void* info, void** data);
}

struct LocalData
{
    uint8_t unk00[0x1b8];
    uint64_t countA;
    void* dataA;
    uint8_t unk1c8[0x280];
    uint64_t countB;
    void* dataB;
    uint8_t unk458[0x1e8];
};

struct Owner
{
    uint8_t unk00[0x215c0];
    void* source;
};

void bnet_BaseHttpRequest_AddServiceToken(Owner* owner, int tag)
{
    LocalData local;
    bnet_Product_ctor(local.unk00, bnet_GlobalInfo_GetProduct(owner->source));

    switch (tag)
    {
    case 0x10:
        if (local.countA != 0)
        {
            void* data = &local.dataA;
            bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(owner, &bnet_PROFANITY_FILTER_KEY_HEADER, &data);
        }
        break;
    case 0x12:
        if (local.countB > 0)
        {
            void* data = &local.dataB;
            bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(owner, &bnet_GSP_API_KEY_HEADER, &data);
        }
        break;
    }
}

// @f4 0x14267f250
namespace ns_bnet_BaseHttpRequest_FullEndpointPath {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char*, ...);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
extern size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t*);

namespace bnet {
class FixedWideString;
extern void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(FixedWideString*, const wchar_t*, size_t);
extern void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(FixedWideString*, const char*, size_t);
extern void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(FixedWideString*, const FixedWideString&);
template<class T> class HeapAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template<class U> HeapAllocator(const HeapAllocator<U>&) {}
    T* allocate(size_t count);
    void deallocate(T* memory, size_t) { bnet_impl_detail_ToValue_ctor_helper(memory); }
};
class FixedWideString {
    std::vector<wchar_t, HeapAllocator<wchar_t> > heap;
public:
    size_t length;
    wchar_t buffer[2000];
    bool hasHeapStorage() const { return heap.capacity() > 0; }
    const wchar_t* data() const { return hasHeapStorage() ? heap.data() : buffer; }
    FixedWideString(const wchar_t* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (!text) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
            return;
        }
        bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(this, text, bnet_impl_StringUtil_CodePointLength_wchar_t(text));
    }
    FixedWideString(const char* text) : length(0) {
        buffer[0] = 0;
        heap.clear();
        bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
    }
    FixedWideString(const FixedWideString& rhs) : length(0) {
        buffer[0] = 0;
        heap.clear();
        if (rhs.hasHeapStorage()) {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, rhs);
            length = rhs.length;
        } else {
            bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(this, rhs.buffer, rhs.length);
        }
    }
    void append(const FixedWideString& rhs) { bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(this, rhs.data(), rhs.length); }
};
struct ContentLocation {
    char metadata[0x120];
    FixedWideString root;
};
class ContentProvider {
public:
    virtual ~ContentProvider();
    virtual unsigned count() const = 0;
    virtual const ContentLocation& location(unsigned index) const = 0;
};
}
bnet::FixedWideString bnet_BaseHttpRequest_FullEndpointPath(const bnet::ContentProvider* provider, unsigned index, const char* name) {
    if (provider) {
        bnet::FixedWideString path(provider->location(index).root.data());
        path.append(bnet::FixedWideString(name));
        return path;
    }
    return bnet::FixedWideString(name);
}
}   // namespace ns_bnet_BaseHttpRequest_FullEndpointPath

// @f4 0x14267f5a0
namespace ns_bnet_BaseHttpRequest_GetOrCreateConnection {
namespace bnet {
// src: RTTI ".?AVIHttpConnectionProvider@bnet@@"; slot names are reasoned.
struct IHttpConnectionProvider {
    virtual bool CanConnect(uint32_t id) = 0;
    virtual void* Connect(uint32_t argument, uint32_t id) = 0;
};
}

// Wide string with 0x80 characters of inline storage; the heap vector is used once it has capacity.
struct FixedStringW128 {
    wchar_t* pBegin;
    wchar_t* pLast;
    wchar_t* pEnd;
    uint64_t length;
    wchar_t inlineText[0x80];
};

// Narrow string with 0x800 characters of inline storage (Append caps it at 0x7ff).
struct FixedString2048 {
    char* pBegin;
    char* pLast;
    char* pEnd;
    uint64_t length;
    char inlineText[0x800];
};

struct HttpServer;
void bnet_ConnectionInfo_Server_ctor_3(HttpServer* server);
void bnet_ConnectionInfo_Server_dtor(HttpServer* server);

// Server address filled from the url text and handed to WinHttpConnect, 0xa70 bytes.
struct HttpServer {
    FixedStringW128 host;     // +0x000, server name for WinHttpConnect
    FixedStringW128 text120;  // +0x120, meaning unknown
    uint16_t port;                      // +0x240
    uint8_t secure;                     // +0x242, copied to the connection
    uint32_t uiUnknown244;              // meaning unknown
    FixedString2048 path;     // +0x248, filled by FixedString Append
    uint64_t uiUnknownA68;              // meaning unknown
    HttpServer() { bnet_ConnectionInfo_Server_ctor_3(this); }
    ~HttpServer() { bnet_ConnectionInfo_Server_dtor(this); }
};

struct Connection {
    uint64_t uiUnknown00;       // meaning unknown
};

struct Object {
    uint64_t uiUnknown00;
    uint32_t id;
    uint8_t useProvider;
    uint8_t ucUnknown0D;
    uint16_t usUnknown0E;
    char* urlBegin;             // +0x10, url text (narrow string with 0x80 inline characters)
    char* urlLast;
    char* urlEnd;
    uint64_t urlLength;
    char urlInline[0x80];       // +0x30
    uint8_t useUrl;
    uint8_t ucUnknownB1;
    uint16_t usUnknownB2;
    uint32_t uiUnknownB4;
    uint16_t port;
    uint16_t usUnknownBA;
    uint32_t uiUnknownBC;
    uint64_t uiUnknownC0;
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    uint64_t uiUnknownD8;
    uint64_t uiUnknownE0;
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint64_t uiUnknown118;
    uint64_t uiUnknown120;
    uint64_t uiUnknown128;
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    bnet::IHttpConnectionProvider* provider;
    uint64_t source170;
    Connection connection;
    uint64_t field180;
    uint64_t uiUnknown188;
    uint64_t status;
};

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_empty[];

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message);
void bnet_ConnectionInfo_SetServer_2(const char* url, uint16_t port, const char* format, HttpServer* server);
void* bnet_HttpConnection_Connect(Connection* connection, HttpServer* server, uint64_t* source);

// src: reasoned from STRING "No connection provider or Url provided" and the WinHttpConnect callee
void* GetHttpConnection(Object* self, uint32_t argument)
{
    if (self->provider && self->useProvider)
    {
        if (!self->provider->CanConnect(self->id))
        {
            self->status = 0x1000000000001ULL;
            return 0;
        }
        return self->provider->Connect(argument, self->id);
    }

    if (!self->useUrl)
    {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "No connection provider or Url provided");
        self->status = 0x1000000000003ULL;
        return 0;
    }

    if (self->field180 == 0)
    {
        HttpServer server;
        const char* url = self->urlEnd == self->urlBegin ? self->urlInline : self->urlBegin;
        bnet_ConnectionInfo_SetServer_2(url, self->port, str_empty, &server);
        self->status = (uint64_t)bnet_HttpConnection_Connect(&self->connection, &server, &self->source170);
        if (self->status != 0)
            return 0;
    }
    return &self->connection;
}
}   // namespace ns_bnet_BaseHttpRequest_GetOrCreateConnection

// @f4 0x1426982c0
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_12_bnet_NetString_4048_1_1 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&b1->s0, pKey);

    Entry2040* b2 = self->ring.Back();
    bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(&b2->s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_12_bnet_NetString_4048_1_1

// @f4 0x142698410
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_bnet_NetString_4048_1_1 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct LocalContainer {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void LocalAppendKV(LocalContainer* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&b1->s0, pKey);

    Entry2040* b2 = self->ring.Back();
    bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(&b2->s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_bnet_NetString_4048_1_1

// @f4 0x1426995c0
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_14_bnet_NetString_4048_1_1 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    Entry2040* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&b1->s0, pKey);

    Entry2040* b2 = self->ring.Back();
    bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(&b2->s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_14_bnet_NetString_4048_1_1

// @f4 0x1426bb4b0
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_char {
// src: reasoned name (pushes a named text entry onto a writer's element stack)
typedef void (*FreeFunc)(void*);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct TextBuffer
{
    char* pBegin;
    char* pCur;
    char* pEnd;
    unsigned __int64 uiCount;
    unsigned short usFlags;

    TextBuffer() : pBegin(0), pEnd(0), uiCount(0), usFlags(0) { pCur = 0; }
    ~TextBuffer() throw() { if (pBegin) bnet_impl_detail_ToValue_ctor_helper(pBegin); }
    void Clear() { uiCount = 0; usFlags = 0; pCur = pBegin; }
    char pad[0x80 - 0x22];
};

struct Element
{
    TextBuffer kName;
    TextBuffer kValue;
    char kStorage[0x2040 - 0x100];
};

struct ElementStack
{
    Element* pCur;
    Element* pBegin;
    Element* pEnd;
    unsigned __int64 uiIndex;
    Element kInline;

    Element* Top() { if (pCur != pBegin) return pCur - 1 + uiIndex; return &kInline - 1 + uiIndex; }
};

struct StringRef { const char* pString; };

void bnet_impl_FixedVector_push_back_NetString(ElementStack* pStack, Element* pElement);
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(TextBuffer* pBuffer, const char* pText);
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char* pText);
void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(TextBuffer* pBuffer, const char* pText, unsigned __int64 uiLength);

struct ElementWriter
{
    char pad[0x1198];
    ElementStack kStack;

    void bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char* pName, const StringRef& kValue);
};

void ElementWriter::bnet_BaseHttpRequest_AddHeader_wchar_t_15_char(const char* pName, const StringRef& kValue)
{
    {
        Element kElement;
        bnet_impl_FixedVector_push_back_NetString(&kStack, &kElement);
    }
    Element* pTop = kStack.Top();
    pTop->kName.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(&pTop->kName, pName);
    pTop = kStack.Top();
    const char* pText = kValue.pString;
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(&pTop->kValue, pText, bnet_impl_StringUtil_CodePointLength_char(pText) + 1);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_char

// @f4 0x1426d5c00
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_10_wchar_t_8 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    BNetBuf* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(s0, pKey);

    BNetBuf* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_10_wchar_t_8

// @f4 0x1426d5d60
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_14_wchar_t_16 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    BNetBuf* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(s0, pKey);

    BNetBuf* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_14_wchar_t_16

// @f4 0x1426d5ec0
namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_wchar_t_7 {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_FixedVector_push_back_NetString(void* ring, const void* item) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* dst, const void* src) throw(...);
    void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* dst, const void* src) throw(...);
}

struct BNetBuf {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf() throw() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct Entry2040 {
    BNetBuf s0;
    BNetBuf s1;
    uint8_t pad100[0x1f40];
};

struct Ring {
    Entry2040* end;
    Entry2040* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040* Back() {
        Entry2040* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container {
    uint8_t pad00[0x1198];
    Ring ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV(Container* self, const void* pKey, const void* pVal) {
    {
        Entry2040 tmp;
        bnet_impl_FixedVector_push_back_NetString(&self->ring, &tmp);
    }
    BNetBuf* s0 = &self->ring.Back()->s0;
    s0->len = 0;
    s0->flags = 0;
    s0->cur = s0->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(s0, pKey);

    BNetBuf* s1 = &self->ring.Back()->s1;
    s1->len = 0;
    s1->flags = 0;
    s1->cur = s1->ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(s1, pVal);
}
}   // namespace ns_bnet_BaseHttpRequest_AddHeader_wchar_t_15_wchar_t_7
