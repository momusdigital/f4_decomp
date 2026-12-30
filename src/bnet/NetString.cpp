// Functions of bnet/NetString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <string.h>
#include <algorithm>
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <xmemory>
#include "shared/TextBuffer.h"

// @f4 0x1425af820
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_NetString_49_1_1_dtor(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

// @f4 0x1425f1f00
namespace ns_bnet_NetString_128_1_1_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_128_1_1_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_NetString_128_1_1_dtor

// @f4 0x14260afd0
void bnet_impl_detail_FixedString_ctor_wchar_t_48(void* apThis);

void* bnet_NetString_48_1_1_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_48(apThis);
	return apThis;
}

// @f4 0x14260aff0
namespace ns_bnet_NetString_48_1_1_ctor_wchar_t {


struct WideFixedString;
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(WideFixedString* self, const wchar_t* ptr);

struct WideFixedString
{
    WideFixedString(const wchar_t* ptr);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

WideFixedString::WideFixedString(const wchar_t* ptr) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(this, ptr);
}

}   // namespace ns_bnet_NetString_48_1_1_ctor_wchar_t

// @f4 0x14260b080
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(void* apThis);

void* bnet_NetString_4048_1_1_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_4048(apThis);
	return apThis;
}

// @f4 0x14260bda0
namespace ns_bnet_NetString_48_1_1_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_48_1_1_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_NetString_48_1_1_dtor

// @f4 0x14260bdd0
namespace ns_bnet_NetString_2000_1_1_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_2000_1_1_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_NetString_2000_1_1_dtor

// @f4 0x14260be00
namespace ns_bnet_NetString_4048_1_1_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_4048_1_1_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_NetString_4048_1_1_dtor

// @f4 0x14260c4f0
// Buffer object that is moved from another one by the out-of-line helper.
struct MovableBuffer
{
    void bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(MovableBuffer& source);
    MovableBuffer* bnet_NetString_48_1_1_operator_assign(MovableBuffer& source);
};

// Moves source into this object and returns this object.
MovableBuffer* MovableBuffer::bnet_NetString_48_1_1_operator_assign(MovableBuffer& source)
{
    bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(source);
    return this;
}

// @f4 0x14260c510
namespace ns_bnet_NetString_2000_1_1_operator_assign {
struct String
{
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* s);
void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(String* self, const char* s, size_t n);

String* bnet_NetString_2000_1_1_operator_assign(String* self, const char* s)
{
    bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(self, s, bnet_impl_StringUtil_CodePointLength_char(s) + 1);
    return self;
}
}   // namespace ns_bnet_NetString_2000_1_1_operator_assign

// @f4 0x14260c550
void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* apThis);

void* bnet_NetString_4048_1_1_operator_assign(void* apThis)
{
	bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(apThis);
	return apThis;
}

// @f4 0x142628140
namespace ns_bnet_NetString_48_1_1_operator_assign_wchar_t {
// Layout of the object operated on by bnet_NetString_48_1_1_operator_assign_wchar_t.
// Offset 0x00 and 0x08 hold pointers, 0x10 is unused here,
// 0x18 holds a 64-bit field and 0x20 a 16-bit field.
struct bnet_NetString_48_1_1_operator_assign_wchar_t_Target {
    void* first;
    void* second;
    uint64_t unused10;
    uint64_t clear18;
    uint16_t clear20;
};

// src: callee at 0x14260cf40, invoked with the object pointer in rcx.
extern "C" void bnet_impl_detail_FixedString_Append_wchar_t_48_1(bnet_NetString_48_1_1_operator_assign_wchar_t_Target* object);

bnet_NetString_48_1_1_operator_assign_wchar_t_Target* bnet_NetString_48_1_1_operator_assign_wchar_t(bnet_NetString_48_1_1_operator_assign_wchar_t_Target* object) {
    object->clear18 = 0;
    object->clear20 = 0;
    object->second = object->first;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(object);
    return object;
}
}   // namespace ns_bnet_NetString_48_1_1_operator_assign_wchar_t

// @f4 0x142628170
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_NetString_4048_1_1_operator_assign_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x142643c40
void bnet_impl_detail_FixedString_ctor_wchar_t_128(void* apThis);

void* bnet_NetString_128_1_1_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_128(apThis);
	return apThis;
}

// @f4 0x142643c60
namespace ns_bnet_NetString_128_1_1_ctor_2 {
class LocalFixedWString;
void bnet_impl_detail_FixedString_Append_wchar_t_128(LocalFixedWString* str, const wchar_t* text, size_t len);   // Append

// src: reasoned name, after FixedWString in the shared symbol map and its Append (bnet_impl_detail_FixedString_Append_wchar_t_128, which
// keeps up to 127 characters in the buffer): a wide string with a 128-character buffer that moves to a heap vector
// when it grows past it
class LocalFixedWString
{
public:
    LocalFixedWString(const LocalFixedWString& rhs);
    ~LocalFixedWString();

    const wchar_t* GetString() const { ptrdiff_t n = kHeap.capacity(); return n ? kHeap.data() : cBuffer; }

    std::vector<wchar_t> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;             // +18
    wchar_t cBuffer[128];        // +20
};


// src: reasoned (copy constructor)
LocalFixedWString::LocalFixedWString(const LocalFixedWString& rhs) :
    uiLength(0)
{
    cBuffer[0] = 0;
    kHeap.clear();
    size_t len = rhs.uiLength;
    bnet_impl_detail_FixedString_Append_wchar_t_128(this, rhs.GetString(), len);
}
}   // namespace ns_bnet_NetString_128_1_1_ctor_2

// @f4 0x142644560
void bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(void* apThis);

void* bnet_NetString_128_1_1_operator_assign(void* apThis)
{
	bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(apThis);
	return apThis;
}

// @f4 0x142644580
namespace ns_bnet_NetString_128_1_1_operator_assign_2 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& bnet_NetString_128_1_1_operator_assign_2(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_128(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_NetString_128_1_1_operator_assign_2(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_128(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_NetString_128_1_1_operator_assign_2

// @f4 0x1426445d0
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_NetString_128_1_1_operator_assign_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x142648190
namespace ns_bnet_NetString_49_1_1_ctor {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (bnet_impl_detail_FixedString_Append_wchar_t_49) is not in the symbol map, so the buffer size is unknown.
class FixedWString
{
public:
    FixedWString(const FixedWString& that);

private:
    void bnet_impl_detail_FixedString_Append_wchar_t_49(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[1];            // 0x20
};

FixedWString::FixedWString(const FixedWString& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_wchar_t_49(that.c_str(), that.length());
}
}   // namespace ns_bnet_NetString_49_1_1_ctor

// @f4 0x1426484b0
namespace ns_bnet_NetString_49_1_1_operator_assign {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& bnet_NetString_49_1_1_operator_assign(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_49(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_NetString_49_1_1_operator_assign(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_49(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_NetString_49_1_1_operator_assign

// @f4 0x142648500
// Returns the length of a zero-terminated string.  src: reasoned name
extern "C" size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
// Assigns a character range to the string object.  src: reasoned name
extern "C" void bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* self, const char* text, size_t size);

// Assigns a zero-terminated string to the object and returns the object.
// src: reasoned name
void* bnet_NetString_49_1_1_operator_assign_char(void* self, const char* text)
{
    size_t length = bnet_impl_StringUtil_CodePointLength_char(text);
    bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(self, text, length + 1);
    return self;
}

// @f4 0x14267de40
void bnet_impl_detail_FixedString_ctor_wchar_t_2000_1(void* apThis);

void* bnet_NetString_2000_1_1_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_2000_1(apThis);
	return apThis;
}

// @f4 0x14267de60
namespace ns_bnet_NetString_2000_1_1_ctor_char {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString : public WideStringBase
{
public:
    WideString(const wchar_t* text);
    void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const wchar_t* text, unsigned __int64 count); // append
};

WideString::WideString(const wchar_t* text)
{
    bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
}
}   // namespace ns_bnet_NetString_2000_1_1_ctor_char

// @f4 0x14267dec0
namespace ns_bnet_NetString_2000_1_1_ctor_wchar_t {
void bnet_impl_detail_FixedString_Append_wchar_t_2000_1(void* self);

struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct Obj
{
    Buffer buffer;
    void* extra;
    short flags;
    Obj();
};

Obj::Obj() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    bnet_impl_detail_FixedString_Append_wchar_t_2000_1(this);
}
}   // namespace ns_bnet_NetString_2000_1_1_ctor_wchar_t

// @f4 0x14267df10
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* self, const char* str, size_t len);

struct StringBufferBase {
    char* begin;
    char* end;
    uint64_t field10;
    uint64_t field18;
    uint16_t field20;

    StringBufferBase() {
        memset(this, 0, 0x22);
        end = begin;
    }

    ~StringBufferBase();
};

// src: reasoned (string buffer constructor from C string)
struct StringBuffer : StringBufferBase {
    explicit StringBuffer(const char* str);
};

StringBuffer::StringBuffer(const char* str) {
    size_t len = bnet_impl_StringUtil_CodePointLength_char(str);
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, str, len + 1);
}

// @f4 0x14267e550
void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void*);

void* bnet_NetString_4048_1_1_operator_assign_wchar_t(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(apArg1);
    return apArg1;
}

// @f4 0x14269a600
namespace ns_bnet_NetString_4048_1_1_ctor_char {
struct BufBase
{
    char* begin;
    char* cur;
    char* end;
    char* limit;
    uint16_t flags;

    BufBase() throw() { char** d = &begin; *d = 0; cur = 0; end = 0; limit = 0; flags = 0; cur = *d; }
    ~BufBase();
    void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const char* s, size_t n);
};

struct Buffer : BufBase
{
    Buffer(const char* s);
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* s);

Buffer::Buffer(const char* s)
{
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(s, bnet_impl_StringUtil_CodePointLength_char(s) + 1);
}
}   // namespace ns_bnet_NetString_4048_1_1_ctor_char

// @f4 0x14269e3a0
namespace ns_bnet_NetString_256_1_1_ctor {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString : public WideStringBase
{
public:
    WideString(const wchar_t* text);
    void bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const wchar_t* text, unsigned __int64 count); // append
};

WideString::WideString(const wchar_t* text)
{
    bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
}
}   // namespace ns_bnet_NetString_256_1_1_ctor

// @f4 0x14269e5d0
namespace ns_bnet_NetString_256_1_1_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_256_1_1_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_NetString_256_1_1_dtor
