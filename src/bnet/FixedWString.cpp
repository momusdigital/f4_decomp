// Functions of bnet/FixedWString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <string.h>
#include <algorithm>
#include <stdarg.h>
#include <type_traits>
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <xmemory>
#include "shared/TextBuffer.h"

// @f4 0x1425af7e0
namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
};

void bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Buffer* buffer)
{
    if (buffer->begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->begin);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x1425f1eb0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260acd0
void bnet_impl_detail_FixedString_ctor_wchar_t_48(void* apThis);

void* bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_48(apThis);
	return apThis;
}

// @f4 0x14260acf0
namespace ns_bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2 {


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

}   // namespace ns_bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2

// @f4 0x14260ad80
namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_ctor {
// src: reasoned name (the wide-character fixed string constructor)
//
// A wide-character string with a 149-character inline buffer. The storage base owns the heap
// buffer a long string allocates, so its destructor is non-trivial.
// The heap block, its length and the local buffer.
class WideStringStorage
{
public:
    WideStringStorage()
    {
        memset(this, 0, offsetof(WideStringStorage, macBuffer));
        macBuffer[0] = 0;
        mpEnd = mpData;
    }
    ~WideStringStorage();

    wchar_t* mpData;         // 00
    wchar_t* mpEnd;          // 08
    wchar_t* mpCapacity;     // 10
    size_t   muiSize;        // 18
    wchar_t  macBuffer[150]; // 20
};

class WideString : public WideStringStorage
{
public:
    WideString(const char* apText);
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);
void bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(WideString* apString, const char* apText, size_t auiLength);

WideString::WideString(const char* apText)
{
    bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, apText, bnet_impl_StringUtil_CodePointLength_char(apText) + 1);
}
}   // namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x14260ade0
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(void* apThis);

void* bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_4048(apThis);
	return apThis;
}

// @f4 0x14260bc20
namespace ns_bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_48_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260bc50
namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260bc80
namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260bcb0
namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x14260c430
void bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(void* apThis);

void* bnet_impl_FixedWString_operator_assign_48_1(void* apThis)
{
	bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(apThis);
	return apThis;
}

// @f4 0x14260c450
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedWString_operator_assign_2000_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x14260c490
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedWString_operator_assign_150_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x14260c4d0
void bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(void* apThis);

void* bnet_impl_FixedWString_operator_assign_4048_1(void* apThis)
{
	bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(apThis);
	return apThis;
}

// @f4 0x14260ed80
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x14260ef60
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_150_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x14261f1f0
namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor_uint64 {


struct Obj
{
    Obj();
    void bnet_impl_detail_FixedString_Append_wchar_t_256_uint64();

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

Obj::Obj() : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_256_uint64();
}

}   // namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor_uint64

// @f4 0x14261f410
namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x1426280d0
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void*);

void* bnet_impl_FixedWString_operator_assign_48_1_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(apArg1);
    return apArg1;
}

// @f4 0x142628100
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedWString_operator_assign_4048_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x1426287a0
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x142643b90
void bnet_impl_detail_FixedString_ctor_wchar_t_128(void* apThis);

void* bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_128(apThis);
	return apThis;
}

// @f4 0x142643bb0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2 {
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

    const wchar_t* GetString() const { return kHeap.capacity() > 0 ? &kHeap[0] : cBuffer; }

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
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2

// @f4 0x1426444b0
void bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(void* apThis);

void* bnet_impl_FixedWString_operator_assign_128_1(void* apThis)
{
	bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(apThis);
	return apThis;
}

// @f4 0x1426444d0
namespace ns_bnet_impl_FixedWString_operator_assign_128_1_2 {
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

    TextWriter& bnet_impl_FixedWString_operator_assign_128_1_2(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_128(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_FixedWString_operator_assign_128_1_2(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_128(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_FixedWString_operator_assign_128_1_2

// @f4 0x142644520
struct ByteString;

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(ByteString* string, const char* data, size_t size);

// Assigns a C string, keeping its terminator, and returns the string.
ByteString* bnet_impl_FixedWString_operator_assign_128_char(ByteString* string, const char* text)
{
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(string, text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
    return string;
}

// @f4 0x1426455f0
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x1426480b0
namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor {


class bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor;
void bnet_impl_detail_FixedString_Append_wchar_t_256_1(bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor* self, const wchar_t* text);

class bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor
{
public:
    bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor(const wchar_t* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

// src: PDB 1.10.155 0x1426480b0
// Constructor: zero the fixed header, point the write cursor at the start,
// then append the initial text.
bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor::bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_256_1(this, text);
}

}   // namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x142648100
namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_ctor {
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
}   // namespace ns_bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_ctor

// @f4 0x142648420
namespace ns_bnet_impl_FixedWString_operator_assign_49_1 {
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

    TextWriter& bnet_impl_FixedWString_operator_assign_49_1(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_49(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_FixedWString_operator_assign_49_1(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_49(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_FixedWString_operator_assign_49_1

// @f4 0x142648470
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedWString_operator_assign_49_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x142648b20
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x14267dd10
void bnet_impl_detail_FixedString_ctor_wchar_t_2000_1(void* apThis);

void* bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_wchar_t_2000_1(apThis);
	return apThis;
}

// @f4 0x14267dd30
namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
}   // namespace ns_bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char

// @f4 0x14267dd90

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct RecordBuffer
{
    RecordBuffer() : first(0), last(0), end(0) {}
    ~RecordBuffer();

    void* first;
    void* last;
    void* end;
};

struct RecordSlots;
void bnet_impl_detail_FixedString_Append_wchar_t_2000_1(RecordSlots* record);

struct RecordSlots
{
	__forceinline RecordSlots() : pEnd(0), uiFlags(0)
	{
		buffer.last = buffer.first;
		bnet_impl_detail_FixedString_Append_wchar_t_2000_1(this);
	}

	RecordBuffer buffer;
	void* pEnd;
	unsigned short uiFlags;
};

// src: PC_PDB_2019 0x14267dd90
// Clears the record, hands the head pointer to the tail and runs the block's setup routine. If
// that setup throws, the record is released here and the exception carries on to the caller.
RecordSlots* bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_ctor_2(RecordSlots* record)
{
	record->RecordSlots::RecordSlots();
	return record;
}


// @f4 0x14267dde0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char {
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
    void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const wchar_t* text, unsigned __int64 count); // append
};

WideString::WideString(const wchar_t* text)
{
    bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char

// @f4 0x14267e520
void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void*);

void* bnet_impl_FixedWString_operator_assign_4048_1_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(apArg1);
    return apArg1;
}

// @f4 0x14269a4a0
namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char {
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
    void bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(const wchar_t* text, unsigned __int64 count); // append
};

WideString::WideString(const wchar_t* text)
{
    bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);
}
}   // namespace ns_bnet_impl_FixedWString_4048_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char

// @f4 0x14269e340
namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char {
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
}   // namespace ns_bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_ctor_char

// @f4 0x14269e7d0
__int64 bnet_impl_StringUtil_CodePointLength_char(const void* apString);
void bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedWString_operator_assign_256_char(void* apThis, const void* apString)
{
	bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_char(apString) + 1);
	return apThis;
}

// @f4 0x14269ea50
uint64_t bnet_impl_StringUtil_CodePointLength_char(void* source);
uint64_t bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_char(source);
    return bnet_impl_FixedWString_256_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(object, source, count + 1);
}

// @f4 0x1426b68b0
namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_uint64 {
void bnet_impl_detail_FixedString_Append_wchar_t_128(void* self);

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
    bnet_impl_detail_FixedString_Append_wchar_t_128(this);
}
}   // namespace ns_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_ctor_uint64
