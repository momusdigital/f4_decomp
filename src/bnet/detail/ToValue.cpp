// Functions of bnet/detail/ToValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <vector>
#include <string.h>
#include <cstddef>

// @f4 0x142606e10
namespace ns_bnet_impl_detail_ToValue_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_ToValue_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_ToValue_dtor

// @f4 0x142606ee0
// A text buffer with 1800 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1800];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_1800_0_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_ToValue_operator_assign(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_ToValue_operator_assign(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_1800_0_uint64(a_other.Text(), a_other.Length());
	return this;
}

// @f4 0x142674cd0
namespace ns_bnet_impl_detail_ToValue_ctor_nullptr_t {
size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);
void bnet_impl_detail_FixedString_Append_1800_0_uint64(void* apSelf, const char* apText, size_t auiLength);

struct BufferBase
{
    std::vector<char> m_data;
    size_t m_len;
    bool m_flag;

    BufferBase() : m_len(0), m_flag(false)
    {
        m_data.clear();
    }
};

struct bnet_impl_detail_ToValue_ctor_nullptr_t : BufferBase
{
    bnet_impl_detail_ToValue_ctor_nullptr_t();
};

bnet_impl_detail_ToValue_ctor_nullptr_t::bnet_impl_detail_ToValue_ctor_nullptr_t()
{
    m_len = 0;
    m_flag = false;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_1800_0_uint64(this, "null", bnet_impl_StringUtil_CodePointLength_char("null"));
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_nullptr_t

// @f4 0x142674d40
namespace ns_bnet_impl_detail_ToValue_ctor_int {

// The text and its write position; it frees itself when the rest of the constructor fails.
struct Storage
{
    __forceinline Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;    // +0x0
    char* current;  // +0x8
    char* limit;    // +0x10
    char* end;      // +0x18
    bool owned;     // +0x20
};

struct Obj
{
    __forceinline Obj(uint32_t arg) { bnet_impl_detail_FixedString_format_1800_0(str_d, arg); }
    void bnet_impl_detail_FixedString_format_1800_0(const char* a, uint32_t b);

    static const char str_d[];
    Storage storage;
};

void* bnet_impl_detail_ToValue_ctor_int(Obj* self, uint32_t arg)
{
    self->Obj::Obj(arg);
    return self;
}

}   // namespace ns_bnet_impl_detail_ToValue_ctor_int

// @f4 0x142674d90
namespace ns_bnet_impl_detail_ToValue_ctor_uint {
extern const char str_u[];
void bnet_impl_detail_FixedString_format_1800_0(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer() : extra(0), flags(0) { range.clear(); }
    ~Buffer();
};

struct Obj : Buffer
{
    Obj(int count);
};

Obj::Obj(int count)
{
    bnet_impl_detail_FixedString_format_1800_0(this, str_u, count);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_uint

// @f4 0x142674de0
namespace ns_bnet_impl_detail_ToValue_ctor_long {
extern const char str_ld[];
void bnet_impl_detail_FixedString_format_1800_0(void* self, const char* text, int count);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer() : extra(0), flags(0) { range.clear(); }
    ~Buffer();
};

struct Obj : Buffer
{
    Obj(int count);
};

Obj::Obj(int count)
{
    bnet_impl_detail_FixedString_format_1800_0(this, str_ld, count);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_long

// @f4 0x142674e30
namespace ns_bnet_impl_detail_ToValue_ctor_ulong {
extern const char str_lu[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Range
{
    char* start;        // 0x00
    char* cursor;       // 0x08
    Range() throw() : start(0), cursor(0) {}
    void Rewind() { cursor = start; }
};

struct Storage
{
    Range range;  // 0x00
    char* end;          // 0x10
    char* limit;        // 0x18
    bool flag;          // 0x20
    Storage() throw() : end(0), limit(0), flag(false) { range.Rewind(); }
    ~Storage()
    {
        if (range.start)
            bnet_impl_detail_ToValue_ctor_helper(range.start);
    }
};

class Buffer_bnet_impl_detail_ToValue_ctor_ulong
{
public:
    Buffer_bnet_impl_detail_ToValue_ctor_ulong(int n);
    void bnet_impl_detail_FixedString_format_1800_0(const char* text, int n);

    Storage storage;
};

Buffer_bnet_impl_detail_ToValue_ctor_ulong::Buffer_bnet_impl_detail_ToValue_ctor_ulong(int n)
{
    bnet_impl_detail_FixedString_format_1800_0(str_lu, n);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_ulong

// @f4 0x142674e80
namespace ns_bnet_impl_detail_ToValue_ctor_float {
extern const char str_f[];
void bnet_impl_detail_FixedString_format_1800_0(void* object, const char* format, ...);

struct ZeroPointer {
    ZeroPointer() : value(0) {}
    uint64_t value;
};

struct StringBase {
    ZeroPointer buffer;
    ZeroPointer end;
    uint64_t capacity;
    uint64_t allocator;
    uint8_t flags;

    StringBase() : capacity(0), allocator(0), flags(0) {
        end.value = buffer.value;
    }
    ~StringBase();
};

class FloatString : public StringBase {
public:
    FloatString(float value);
};

// src: reasoned name, string constructor formatting a float via variadic bnet_impl_detail_FixedString_format_1800_0
FloatString::FloatString(float value) {
    bnet_impl_detail_FixedString_format_1800_0(this, str_f, value);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_float

// @f4 0x142674ee0
namespace ns_bnet_impl_detail_ToValue_ctor_double {
void bnet_impl_detail_FixedString_format_1800_0(void* self, const char* format, ...); // formats into the string

// Owns the text; its constructor leaves an empty string behind.
struct Buffer
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer() : extra(0), flags(0) { range.clear(); }
    ~Buffer();
};

struct Obj : Buffer
{
    Obj(double value);
};

Obj::Obj(double value)
{
    bnet_impl_detail_FixedString_format_1800_0(this, "%f", value);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_double

// @f4 0x1426750a0
namespace ns_bnet_impl_detail_ToValue_ctor_int64 {
void bnet_impl_detail_FixedString_format_1800_0(void* self, const char* format, __int64 value);

// Owns the text; its constructor leaves an empty string behind.
struct Buffer
{
    struct Range
    {
        void* first;
        void* last;
        void* end;
        Range() : first(0), last(0), end(0) {}
        void clear() { last = first; }
    };
    Range range;
    void* extra;
    char flags;

    Buffer() : extra(0), flags(0) { range.clear(); }
    ~Buffer();
};

struct Obj : Buffer
{
    Obj(__int64 value);
};

Obj::Obj(__int64 value)
{
    bnet_impl_detail_FixedString_format_1800_0(this, "%I64i", value);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_int64

// @f4 0x1426750f0
namespace ns_bnet_impl_detail_ToValue_ctor_uint64 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Storage
{
    Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage()
    {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

class Buffer_bnet_impl_detail_ToValue_ctor_uint64
{
public:
    Buffer_bnet_impl_detail_ToValue_ctor_uint64(unsigned long long value);
    void bnet_impl_detail_FixedString_format_1800_0(const char* format, unsigned long long value);

    Storage storage;
};

Buffer_bnet_impl_detail_ToValue_ctor_uint64::Buffer_bnet_impl_detail_ToValue_ctor_uint64(unsigned long long value)
{
    bnet_impl_detail_FixedString_format_1800_0("%I64u", value);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_uint64

// @f4 0x142675140
namespace ns_bnet_impl_detail_ToValue_ctor_bool {

size_t bnet_impl_StringUtil_CodePointLength_char(const char*);

// The text and its write position; it frees itself when the rest of the constructor fails.
struct Storage
{
    __forceinline Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;    // +0x0
    char* current;  // +0x8
    char* limit;    // +0x10
    char* end;      // +0x18
    bool owned;     // +0x20
};

struct Object
{
    __forceinline Object(bool b)
    {
        if (b)
            bnet_impl_detail_FixedString_Append_1800_0_uint64("true", bnet_impl_StringUtil_CodePointLength_char("true"));
        else
            bnet_impl_detail_FixedString_Append_1800_0_uint64("false", bnet_impl_StringUtil_CodePointLength_char("false"));
    }
    void bnet_impl_detail_FixedString_Append_1800_0_uint64(const char* text, size_t length);

    Storage storage;
};

void* bnet_impl_detail_ToValue_ctor_bool(Object* apArg1, bool b)
{
    apArg1->Object::Object(b);
    return apArg1;
}

}   // namespace ns_bnet_impl_detail_ToValue_ctor_bool

// @f4 0x142675c00
// 0x142675c00

extern "C" void bnet_impl_detail_ToValue_GetJsonChar(const char* ch, const char** outStr, size_t* outLen) {
    *outStr = ch;
    *outLen = 1;
    switch (*ch) {
    case '"':
        *outStr = "\\\"";
        *outLen = 2;
        break;
    case '\\':
        *outStr = "\\\\";
        *outLen = 2;
        break;
    case '/':
        *outStr = "\\/";
        *outLen = 2;
        break;
    case '\n':
        *outStr = "\\n";
        *outLen = 2;
        break;
    case '\r':
        *outStr = "\\r";
        *outLen = 2;
        break;
    case '\t':
        *outStr = "\\t";
        *outLen = 2;
        break;
    }
}
