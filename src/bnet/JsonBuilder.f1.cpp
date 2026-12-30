// Functions of bnet/JsonBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>
#include <type_traits>

// @f4 0x1426069a0
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_std_nullptr_t {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* object);

struct Buffer
{
    void* data;
    uint8_t unk08[8];
    void* bufferPtr;
    uint8_t unk18[8];
    uint8_t buffer[0x710];

    void* Get() const
    {
        void* value = data;
        if (bufferPtr == value)
            value = (void*)buffer;
        return value;
    }

    ~Buffer()
    {
        if (data)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

void bnet_impl_JsonBuilder_AddSeparator(void* object, void* data, void* source, void* extra);
void bnet_impl_JsonBuilder_AddKey(void* object, void* data);
Buffer bnet_impl_detail_ToValue_ctor_nullptr_t(void* source);
void bnet_impl_detail_FixedString_Append_char_4096(void* object, void* value);

void bnet_impl_JsonBuilder_AddKeyValue_std_nullptr_t(void* object, void* data, void* source, void* extra)
{
    bnet_impl_JsonBuilder_AddSeparator(object, data, source, extra);
    bnet_impl_JsonBuilder_AddKey(object, data);

    bnet_impl_detail_FixedString_Append_char_4096(object, bnet_impl_detail_ToValue_ctor_nullptr_t(source).Get());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_std_nullptr_t

// @f4 0x142606a30
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_char {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

void bnet_impl_JsonBuilder_AddSeparator(void* self);
void bnet_impl_JsonBuilder_AddKey(void* self, void* a);
void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* s);

struct Text;
Text bnet_impl_detail_ToValue_ctor_char(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void bnet_impl_JsonBuilder_AddKeyValue_char(void* self, void* a, __int64 v)
{
    bnet_impl_JsonBuilder_AddSeparator(self);
    bnet_impl_JsonBuilder_AddKey(self, a);
    bnet_impl_detail_FixedString_Append_char_4096(self, bnet_impl_detail_ToValue_ctor_char(v).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_char

// @f4 0x142606ac0
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bnet_Product_BILoggingPlatform {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

void bnet_impl_JsonBuilder_AddSeparator(void* self);
void bnet_impl_JsonBuilder_AddKey(void* self, void* a);
void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* s);

struct Text;
Text bnet_impl_detail_ToValue_ctor_Product(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void bnet_impl_JsonBuilder_AddKeyValue_bnet_Product_BILoggingPlatform(void* self, void* a, int v)
{
    bnet_impl_JsonBuilder_AddSeparator(self);
    bnet_impl_JsonBuilder_AddKey(self, a);
    bnet_impl_detail_FixedString_Append_char_4096(self, bnet_impl_detail_ToValue_ctor_Product(v, 0).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bnet_Product_BILoggingPlatform

// @f4 0x142606b50
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_int64 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

void bnet_impl_JsonBuilder_AddSeparator(void* self);
void bnet_impl_JsonBuilder_AddKey(void* self, void* a);
void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* s);

struct Text;
Text bnet_impl_detail_ToValue_ctor_int64(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void bnet_impl_JsonBuilder_AddKeyValue_int64(void* self, void* a, __int64 v)
{
    bnet_impl_JsonBuilder_AddSeparator(self);
    bnet_impl_JsonBuilder_AddKey(self, a);
    bnet_impl_detail_FixedString_Append_char_4096(self, bnet_impl_detail_ToValue_ctor_int64(v).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_int64

// @f4 0x142606be0
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

void bnet_impl_JsonBuilder_AddSeparator(void* self);
void bnet_impl_JsonBuilder_AddKey(void* self, void* a);
void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* s);

struct Text;
Text bnet_impl_detail_ToValue_ctor_uint64(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64(void* self, void* a, __int64 v)
{
    bnet_impl_JsonBuilder_AddSeparator(self);
    bnet_impl_JsonBuilder_AddKey(self, a);
    bnet_impl_detail_FixedString_Append_char_4096(self, bnet_impl_detail_ToValue_ctor_uint64(v).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_unsigned_int64

// @f4 0x14262b530
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bool {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Result
{
    void* data;
    uint8_t unk08[0x08];
    void* bufferPtr;
    uint8_t unk18[0x08];
    uint8_t buffer[0x710];
    void* Get() const { void* v = data; if (bufferPtr == v) v = (void*)buffer; return v; }
    ~Result() { if (data) bnet_impl_detail_ToValue_ctor_helper(data); }
};

void bnet_impl_JsonBuilder_AddSeparator(void* object, void* data);
void bnet_impl_JsonBuilder_AddKey(void* object, void* data);
Result bnet_impl_detail_ToValue_ctor_bool(uint8_t flag);
void bnet_impl_detail_FixedString_Append_char_4096(void* object, void* value);

void bnet_impl_JsonBuilder_AddKeyValue_bool(void* object, void* data, uint8_t flag)
{
    bnet_impl_JsonBuilder_AddSeparator(object, data);
    bnet_impl_JsonBuilder_AddKey(object, data);

    bnet_impl_detail_FixedString_Append_char_4096(object, bnet_impl_detail_ToValue_ctor_bool(flag).Get());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bool

// @f4 0x14262b890
namespace ns_bnet_impl_JsonBuilder_Push_char {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    void bnet_impl_JsonBuilder_AddSeparator(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 bnet_impl_detail_ToValue_ctor_char(const void* key);
void bnet_impl_detail_FixedString_Append_char_4096(void* ctx, const char* path);

// src: reasoned name 0x14262b890
void BnetFetchByKey(void* ctx, const void* key)
{
    bnet_impl_JsonBuilder_AddSeparator(ctx);
    bnet_impl_detail_FixedString_Append_char_4096(ctx, bnet_impl_detail_ToValue_ctor_char(key).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_Push_char

// @f4 0x14262df80
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_int {
// The library's free hook (the unit frees through this pointer).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* pMem);

// Reasoned layout: a string with an in-place buffer; the heap block is used when it has grown past the buffer.
struct FormatBuffer {
    ~FormatBuffer()
    {
        if (pData)
            bnet_impl_detail_ToValue_ctor_helper(pData);
    }

    const char* c_str() const { return pCapacityEnd == pData ? kInline : pData; }

    char* pData;          // 00
    char* pEnd;           // 08
    char* pCapacityEnd;   // 10
    void* pad18;          // 18
    char kInline[0x710];  // 20
};

// Formats the given value into a new buffer.
FormatBuffer bnet_impl_detail_ToValue_ctor_int(int aiValue);
void bnet_impl_JsonBuilder_AddSeparator(void* apSelf, void* apArg, int aiValue);
void bnet_impl_JsonBuilder_AddKey(void* apSelf, void* apArg);
void bnet_impl_detail_FixedString_Append_char_4096(void* apSelf, const char* apText);

// src: inferred 0x14262df80 (bnet region, no symbol)
void bnet_impl_JsonBuilder_AddKeyValue_int(void* apSelf, void* apArg, int aiValue)
{
    bnet_impl_JsonBuilder_AddSeparator(apSelf, apArg, aiValue);
    bnet_impl_JsonBuilder_AddKey(apSelf, apArg);
    bnet_impl_detail_FixedString_Append_char_4096(apSelf, bnet_impl_detail_ToValue_ctor_int(aiValue).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_int

// @f4 0x142667600
namespace ns_bnet_impl_JsonBuilder_Push_int {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    void bnet_impl_JsonBuilder_AddSeparator(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 bnet_impl_detail_ToValue_ctor_int(uint32_t id);
void bnet_impl_detail_FixedString_Append_char_4096(void* ctx, const char* path);

// src: reasoned name 0x142667600
void BnetFetchById(void* ctx, uint32_t id)
{
    bnet_impl_JsonBuilder_AddSeparator(ctx);
    bnet_impl_detail_FixedString_Append_char_4096(ctx, bnet_impl_detail_ToValue_ctor_int(id).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_Push_int

// @f4 0x142685ac0
namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p); // bnet free

void bnet_impl_JsonBuilder_AddSeparator(void* self);
void bnet_impl_JsonBuilder_AddKey(void* self, void* a);
void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* s);

struct Text;
Text bnet_impl_detail_ToValue_ctor_VCCS(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(void* self, void* a, int v)
{
    bnet_impl_JsonBuilder_AddSeparator(self);
    bnet_impl_JsonBuilder_AddKey(self, a);
    bnet_impl_detail_FixedString_Append_char_4096(self, bnet_impl_detail_ToValue_ctor_VCCS(v, 0).c_str());
}
}   // namespace ns_bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id

// @f4 0x1426c3b50
// A bnet HTTP request set-up step: prepares the request, attaches the session, then builds a URL string from an id and
// hands it to the request.  Real names unknown (neighbours are bnet HttpRequest code); reasoned names.

namespace bnet
{
    class Session;

    // bnet's free hook (set at startup).
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

    // Fixed-capacity string with heap overflow, as built by the URL builders.
    class UrlString
    {
    public:
        ~UrlString()
        {
            if (m_pHeapBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_pHeapBegin);
                m_pHeapBegin = 0;
                m_pHeapEnd = 0;
                m_pHeapCapacity = 0;
            }
        }

        const char* c_str() const { return m_pHeapCapacity == m_pHeapBegin ? m_acBuffer : m_pHeapBegin; }

        char*    m_pHeapBegin;     // 00
        char*    m_pHeapEnd;       // 08
        char*    m_pHeapCapacity;  // 10
        uint64_t m_uiLength;       // 18
        char     m_acBuffer[0x710];// 20
    };

    UrlString bnet_impl_detail_ToValue_ctor_SecretQuestion(int aiId, int aiFlags);

    class LocalHttpRequest
    {
    public:
        void Setup(const Session* apSession, int aiId);
    };

    void bnet_impl_JsonBuilder_AddSeparator(LocalHttpRequest* apThis);
    void bnet_impl_JsonBuilder_AddKey(LocalHttpRequest* apThis, const Session* apSession);
    void bnet_impl_detail_FixedString_Append_char_4096(LocalHttpRequest* apThis, const char* apUrl);

    void LocalHttpRequest::Setup(const Session* apSession, int aiId)
    {
        bnet_impl_JsonBuilder_AddSeparator(this);
        bnet_impl_JsonBuilder_AddKey(this, apSession);
        bnet_impl_detail_FixedString_Append_char_4096(this, bnet_impl_detail_ToValue_ctor_SecretQuestion(aiId, 0).c_str());
    }
}
