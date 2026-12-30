// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <algorithm>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <stdarg.h>
#include <vector>
#include <xutility>
#include <cstdarg>
#include <cstring>
#include <atomic>
#include <windows.h>
#include <memory>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include <xmemory>
#include <stdexcept>
#include <xmmintrin.h>
#include <winhttp.h>
#include "BSTArray.h"
#include <assert.h>
#include <stddef.h>
#include <bitset>
#include <Windows.h>
#include <cstddef>
#include <stdlib.h>
#include <thr/xtimec.h>
#include <random>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <xmemory0>
#include "shared/FixedVectorBase.h"
#include "shared/SmallBufferArray.h"
#include "shared/TextBuffer.h"

// @f4 0x1425a9020
namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_40(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_40(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1

// @f4 0x1425a9110
namespace ns_bnet_impl_detail_FixedString_dtor_char_40 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_40(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_40

// @f4 0x1425ab7e0
namespace ns_bnet_impl_detail_FixedString_Append_char_40 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_40_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_40(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_40_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_40

// @f4 0x1425ab850
namespace ns_bnet_impl_detail_FixedString_Append_40_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 39;
    }

    void bnet_impl_detail_FixedString_Append_40_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[40];
};

void FixedString::bnet_impl_detail_FixedString_Append_40_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_40_uint64

// @f4 0x1425ac8a0
namespace ns_bnet_impl_detail_FixedString_capacity_40_1 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr27(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x27;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_40_1

// @f4 0x1425ac900
namespace ns_bnet_impl_detail_FixedString_data_char_40 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_char_40(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_char_40

// @f4 0x1425ac960
namespace ns_bnet_impl_detail_FixedString_length_40 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    void* unk18;
};

void* bnet_impl_detail_FixedString_length_40(C* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_40

// @f4 0x1425ac9c0
namespace ns_bnet_impl_detail_FixedString_size_40 {
// Stand-in layout for the object this getter reads; fields named by offset.
struct Unk1425AC9C0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the object.
void* bnet_impl_detail_FixedString_size_40(Unk1425AC9C0* obj) {
    return obj->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_size_40

// @f4 0x1425af750
namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425af780
namespace ns_bnet_impl_detail_FixedString_dtor_char_65 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_65(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_65

// @f4 0x1425af7b0
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_49 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_49(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_49

// @f4 0x1425df330
namespace ns_bnet_impl_detail_FixedString_dtor_char_1100 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_1100(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_1100

// @f4 0x1425df360
namespace ns_bnet_impl_detail_FixedString_dtor_char_1800 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_1800(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_1800

// @f4 0x1425df390
namespace ns_bnet_impl_detail_FixedString_dtor_char_2000 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_2000(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_2000

// @f4 0x1425dfae0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_2000 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_2000() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_2000() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_2000

// @f4 0x1425e27c0
namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1 {


namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const char* text) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(text);
    }
    void Append(const char* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 10, 1, 1, StdAllocator<char>>::FixedString(const char*);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1

// @f4 0x1425e5c50
void bnet_impl_detail_FixedString_vFormat_32_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_32_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_32_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x1425e5c80
namespace ns_bnet_impl_detail_FixedString_reserve_char_32 {
struct ByteBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* limit;

    size_t Capacity() const { return limit - begin; }
    size_t MaxSize() const { return std::allocator<uint8_t>().max_size(); }
};

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* format, ...);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(ByteBuffer* buffer, size_t capacity);

void bnet_impl_detail_FixedString_reserve_char_32(ByteBuffer* buffer, size_t requested)
{
    if (requested > 32)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);

        if (buffer->Capacity() < requested)
        {
            if (buffer->MaxSize() < requested)
                std::_Xlength_error("vector<T> too long");
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(buffer, requested);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_32

// @f4 0x1425e5d90
namespace ns_bnet_impl_detail_FixedString_vFormat_32_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_32(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_32(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_32_1

// @f4 0x1425e8ce0
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1_0 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_256_1_0(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_256_1_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1_0

// @f4 0x1425e9360
namespace ns_bnet_impl_detail_FixedString_dtor_256_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_256_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_256_0

// @f4 0x1425e97a0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_1_0 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_256_1_0(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_256_1_0(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_1_0

// @f4 0x1425e9d50
namespace ns_bnet_impl_detail_FixedString_Append_char_256_1_0 {
struct FixedString;
struct LogSink;
extern LogSink* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_char_256_1(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int severity, const char* category, const char* message, ...);

void bnet_impl_detail_FixedString_Append_char_256_1_0(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
    else
    {
        size_t length = bnet_impl_StringUtil_CodePointLength_char(text);
        bnet_impl_detail_FixedString_Append_char_256_1(destination, text, length);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_1_0

// @f4 0x1425f0a70
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0 {
void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_char_256_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0

// @f4 0x1425f0aa0
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_2 {
struct bnet_impl_detail_FixedString_ctor_char_256_0_2;
void bnet_impl_detail_FixedString_Append_char_256_0(bnet_impl_detail_FixedString_ctor_char_256_0_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_char_256_0_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_char_256_0_2();
};

bnet_impl_detail_FixedString_ctor_char_256_0_2::bnet_impl_detail_FixedString_ctor_char_256_0_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_2

// @f4 0x1425f0ad0
namespace ns_bnet_impl_detail_FixedString_ctor_257_0 {
struct bnet_impl_detail_FixedString_ctor_257_0;
void bnet_impl_detail_FixedString_Append_char_257_0(bnet_impl_detail_FixedString_ctor_257_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_257_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_257_0();
};

bnet_impl_detail_FixedString_ctor_257_0::bnet_impl_detail_FixedString_ctor_257_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_257_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_257_0

// @f4 0x1425f1d60
namespace ns_bnet_impl_detail_FixedString_dtor_char_2048 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_2048(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_2048

// @f4 0x1425f1d90
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_128 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_128(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_128

// @f4 0x1425f35b0
namespace ns_bnet_impl_detail_FixedString_Append_char_256_0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_256_0(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_0

// @f4 0x1425f3620
namespace ns_bnet_impl_detail_FixedString_Append_char_257_0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_257_0_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_257_0(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_257_0_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_257_0

// @f4 0x1425f4aa0
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_257_0()
{
    return false;
}

// @f4 0x1425f94d0
namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_ctor {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_4(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_4(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f9510
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_1 {
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_char_256_0_1(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_0_1

// @f4 0x1425f9540
namespace ns_bnet_impl_detail_FixedString_ctor_char_33_0 {
void bnet_impl_detail_FixedString_Append_33_0_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_char_33_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_33_0_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_33_0

// @f4 0x1425f9570
namespace ns_bnet_impl_detail_FixedString_ctor_37_0 {
void bnet_impl_detail_FixedString_Append_37_0(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_37_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_37_0(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_37_0

// @f4 0x1425f95a0
namespace ns_bnet_impl_detail_FixedString_ctor_char_65 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_65(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_65(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_65

// @f4 0x1425f95e0
namespace ns_bnet_impl_detail_FixedString_ctor_129_0 {
void bnet_impl_detail_FixedString_Append_129_0_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_ctor_129_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_129_0_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_129_0

// @f4 0x1425f9e50
namespace ns_bnet_impl_detail_FixedString_operator_assign_257_0 {
struct bnet_impl_detail_FixedString_operator_assign_257_0;
void bnet_impl_detail_FixedString_Append_char_257_0(bnet_impl_detail_FixedString_operator_assign_257_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_257_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_257_0();
};

bnet_impl_detail_FixedString_operator_assign_257_0::bnet_impl_detail_FixedString_operator_assign_257_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_257_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_257_0

// @f4 0x1425f9e80
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_40_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_40_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_40_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1

// @f4 0x1425f9ef0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_40(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_40(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1_2

// @f4 0x1425fa380
namespace ns_bnet_impl_detail_FixedString_Append_char_4 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_4_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_4(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_4_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_4

// @f4 0x1425fa3f0
namespace ns_bnet_impl_detail_FixedString_Append_4_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3;
    }

    void bnet_impl_detail_FixedString_Append_4_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4];
};

void FixedString::bnet_impl_detail_FixedString_Append_4_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4_uint64

// @f4 0x1425fa6f0
namespace ns_bnet_impl_detail_FixedString_Append_char_65 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_65_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_65(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_65_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_65

// @f4 0x1425fa760
namespace ns_bnet_impl_detail_FixedString_Append_65_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 64;
    }

    void bnet_impl_detail_FixedString_Append_65_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[65];
};

void FixedString::bnet_impl_detail_FixedString_Append_65_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_65_uint64

// @f4 0x1425fc1b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0 {
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* dst, const char* src, void* ptr);

struct Base {
    uint8_t pad00[0x8];
    void* ptr;
};

struct MoveObj : Base {
    char buf[8];

    MoveObj* MoveConstruct(MoveObj* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_char_512_0_uint64, and clearing source.
// src: reasoned name
MoveObj* MoveObj::MoveConstruct(MoveObj* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0

// @f4 0x1425fcbf0
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char()
{
    return false;
}

// @f4 0x1425fe640
namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, int Capacity, int Grow, int Terminate, class Allocator>
class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[Capacity];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
    void copyFrom(const FixedString& other) { Append(other.data(), other.size()); }
private:
    void Append(const C*, size_t);
};
} } }

class InlineStringViewCopy32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringViewCopy32(const InlineStringViewCopy32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringViewCopy32::InlineStringViewCopy32(const InlineStringViewCopy32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1

// @f4 0x1425fe6a0
namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_40_uint64(const char*, size_t);
    InlineStringValue40(const InlineStringValue40& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue40::InlineStringValue40(const InlineStringValue40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_40_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1_2

// @f4 0x1425fe700
namespace ns_bnet_impl_detail_FixedString_ctor_char_2000_1 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_2000_uint64(const char*, size_t);
    InlineStringValue2000(const InlineStringValue2000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2000::InlineStringValue2000(const InlineStringValue2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_2000_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_2000_1

// @f4 0x1425ff280
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_32_1 {
// A text buffer with 32 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[32];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_32_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_32_1(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_32_1(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_32_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_32_1

// @f4 0x1425ff2d0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0_2 {
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_operator_assign_char_512_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0_2

// @f4 0x1425ff300
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1_3 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_40_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_40_1_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_40_1_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_40_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_40_1_3

// @f4 0x1425ff350
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_1 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_64_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_64_1(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_64_1(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_64_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_1

// @f4 0x1425ff3a0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2000_1 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_2000_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_2000_1(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_2000_1(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_2000_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2000_1

// @f4 0x1425ffab0
namespace ns_bnet_impl_detail_FixedString_Append_2000_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1999;
    }

    void bnet_impl_detail_FixedString_Append_2000_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[2000];
};

void FixedString::bnet_impl_detail_FixedString_Append_2000_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_2000_uint64

// @f4 0x142606de0
namespace ns_bnet_impl_detail_FixedString_dtor_1800_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_1800_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_1800_0

// @f4 0x142606e90
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1800_1 {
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
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_1800_0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_1800_0(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_1800_0_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1800_1

// @f4 0x142606f30
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_4096 {
void bnet_impl_detail_FixedString_Append_char_4096(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_char_4096(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_4096(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_4096

// @f4 0x142607250
namespace ns_bnet_impl_detail_FixedString_Append_char_4096 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_4096_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_4096(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_4096_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_4096

// @f4 0x1426072c0
namespace ns_bnet_impl_detail_FixedString_Append_4096_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4095;
    }

    void bnet_impl_detail_FixedString_Append_4096_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4096];
};

void FixedString::bnet_impl_detail_FixedString_Append_4096_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4096_uint64

// @f4 0x1426074b0
namespace ns_bnet_impl_detail_FixedString_Append_1800_0_uint64 {
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern void* bnet_Logger_s_logFct;
void* bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char*, const char*);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void*, uint64_t);

struct FixedString
{
    char* m_first;
    char* m_last;
    char* m_end;
    uint64_t m_size;
    char m_buffer[1800];

    uint64_t MaxLength() const
    {
        uint64_t cap = m_end - m_first;
        return cap != 0 ? cap - 1 : 1799;
    }

    void Append(const char* str, uint64_t len);
};

void FixedString::Append(const char* str, uint64_t len)
{
    if (str != 0)
    {
        if (len != 0)
        {
            bool usingDynamic = (m_end - m_first) != 0;
            uint64_t newSize = m_size + len;
            if (usingDynamic || newSize > MaxLength())
            {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newSize + 1);
                if (!usingDynamic)
                {
                    memcpy(m_first, m_buffer, m_size + 1);
                    m_buffer[0] = 0;
                }
                memcpy(m_first + m_size, str, len);
                m_first[newSize] = 0;
                m_size = newSize;
            }
            else
            {
                uint64_t toCopy = (std::min)(MaxLength() - m_size, len);
                memcpy(m_buffer + m_size, str, toCopy);
                m_size += toCopy;
                m_buffer[m_size] = 0;
            }
        }
    }
    else if (len != 0)
    {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1800_0_uint64

// @f4 0x14260a950
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_0 {
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* dst, const char* src, void* ptr);

struct Base {
    uint8_t pad00[0x8];
    void* ptr;
};

struct MoveObj : Base {
    char buf[8];

    MoveObj* MoveConstruct(MoveObj* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_char_512_0_uint64, and clearing source.
// src: reasoned name
MoveObj* MoveObj::MoveConstruct(MoveObj* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_0

// @f4 0x14260a9b0
namespace ns_bnet_impl_detail_FixedString_ctor_char_1500 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove;
extern void bnet_impl_detail_FixedString_Append_1500_uint64(FixedStringMove* self, const char* s, size_t n);

class FixedStringMove {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove(FixedStringMove&& other);
    FixedStringMove() : heap(), len(0) {}
};

// bnet_impl_detail_FixedString_ctor_char_1500 is the move constructor of the 32-character fixed string.
FixedStringMove::FixedStringMove(FixedStringMove&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_1500_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1500

// @f4 0x14260aa60
namespace ns_bnet_impl_detail_FixedString_ctor_2000_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_2000_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_2000_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_2000_uint64

// @f4 0x14260aaa0
namespace ns_bnet_impl_detail_FixedString_ctor_150_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_150_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_150_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_150_uint64

// @f4 0x14260aae0
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_48_1 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW48 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[48];

    FixedStringW48(FixedStringW48&& other);
};

FixedStringW48::FixedStringW48(FixedStringW48&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_48_1

// @f4 0x14260ab70
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_48_1_2 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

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

}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_48_1_2

// @f4 0x14260ac20
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_4048 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW4048 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[4048];

    FixedStringW4048(FixedStringW4048&& other);
};

FixedStringW4048::FixedStringW4048(FixedStringW4048&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_4048

// @f4 0x14260b980
namespace ns_bnet_impl_detail_FixedString_dtor_char_4096 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_4096(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_4096

// @f4 0x14260b9b0
namespace ns_bnet_impl_detail_FixedString_dtor_char_1500 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_1500(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_1500

// @f4 0x14260b9e0
namespace ns_bnet_impl_detail_FixedString_dtor_char_150 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_150(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_150

// @f4 0x14260ba10
namespace ns_bnet_impl_detail_FixedString_dtor_4000_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_4000_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_4000_0

// @f4 0x14260ba40
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_48 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_48(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_48

// @f4 0x14260ba70
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_2000 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_2000(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_2000

// @f4 0x14260baa0
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_150 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_150(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_150

// @f4 0x14260bad0
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_4048 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_wchar_t_4048(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_4048

// @f4 0x14260c350
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1 {
struct FixedString48;
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(FixedString48*,const wchar_t*,size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64((FixedString48*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1

// @f4 0x14260c3c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1 {
struct FixedString4048;
void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(FixedString4048*,const wchar_t*,size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a large inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64((FixedString4048*)self, other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1

// @f4 0x14260c700
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048 {
void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048(void* apThis)
{
	bnet_impl_detail_FixedString_Append_wchar_t_4048_1(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048

// @f4 0x14260caf0
namespace ns_bnet_impl_detail_FixedString_Append_char_512 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_512(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_512

// @f4 0x14260cb60
namespace ns_bnet_impl_detail_FixedString_Append_1500_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1499;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1500];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1500_uint64

// @f4 0x14260cd50
namespace ns_bnet_impl_detail_FixedString_Append_150_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 149;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[150];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_150_uint64

// @f4 0x14260cf40
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_48_1 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_48_1

// @f4 0x14260d1c0
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_4048_1 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_4048_1

// @f4 0x14260ea70
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_41_0()
{
    return false;
}

// @f4 0x14260ea80
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_2000()
{
    return true;
}

// @f4 0x14260ea90
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_150 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_150()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_150

// @f4 0x14260ead0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_41_0 {
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_41_0()
{
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_41_0

// @f4 0x14260eae0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1500 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1500() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1500() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_1500

// @f4 0x14260eaf0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_150 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_150() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_150() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_150

// @f4 0x14260eb00
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4000_0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4000_0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4000_0() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4000_0

// @f4 0x14260eb10
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_48 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_48: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_48() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_48() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_48

// @f4 0x14260eb20
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_2000 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_2000: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_2000() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_2000() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_2000

// @f4 0x14260eb30
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_150 {
char bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_150(__int64* pField0) {
    __int64* pField10 = pField0 + 2;
    __int64 half = (*pField10 - *pField0) >> 1;
    return half > 0 || half < 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_150

// @f4 0x14260eb40
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_4048 {
// bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_4048: tells whether a buffer of 16-bit units spans any: its size, the count of units from its start
// pointer to the end pointer at +0x10, is above zero. A private stand-in in own words, the untouched field named by
// its offset.

struct UnitBuffer
{
    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_4048() const;
    size_t size() const { return end - start; }

    uint16_t* start;
    uint8_t unknown08[8];
    uint16_t* end;
};

bool UnitBuffer::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_4048() const
{
    return size() > 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_wchar_t_4048

// @f4 0x14260fc00
namespace ns_bnet_impl_detail_FixedString_append_char_512_0 {
void bnet_impl_detail_FixedString_Append_char_512(void* apThis);

void* bnet_impl_detail_FixedString_append_char_512_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_512(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_char_512_0

// @f4 0x14260fc20
namespace ns_bnet_impl_detail_FixedString_append_char_512_0_uint64 {
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_char_512_0_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_512_0_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_char_512_0_uint64

// @f4 0x1426109e0
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_2000 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[2000];

    void bnet_impl_detail_FixedString_resize_wchar_t_2000(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_wchar_t_2000(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 1999)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_2000

// @f4 0x142610a90
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_150 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[150];

    void bnet_impl_detail_FixedString_resize_wchar_t_150(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_wchar_t_150(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 149)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_150

// @f4 0x142611c50
namespace ns_bnet_impl_detail_FixedString_ctor_16_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class DynFixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[16];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue16 : public DynFixedString {
public:
    InlineStringValue16(const InlineStringValue16& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue16::InlineStringValue16(const InlineStringValue16& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_16_0

// @f4 0x142611cb0
namespace ns_bnet_impl_detail_FixedString_ctor_char_80 {
// Copy constructor (append function bnet_impl_detail_FixedString_Append_80_uint64 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class LocalDynFixedString
{
public:
    LocalDynFixedString(const LocalDynFixedString& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void bnet_impl_detail_FixedString_Append_80_uint64(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

LocalDynFixedString::LocalDynFixedString(const LocalDynFixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    bnet_impl_detail_FixedString_Append_80_uint64(other.c_str(), length);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_80

// @f4 0x142612080
namespace ns_bnet_impl_detail_FixedString_dtor_16_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_16_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_16_0

// @f4 0x1426120b0
namespace ns_bnet_impl_detail_FixedString_dtor_char_80 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_80(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_80

// @f4 0x142612520
namespace ns_bnet_impl_detail_FixedString_Append_80_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 79;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[80];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_80_uint64

// @f4 0x142618a60
namespace ns_bnet_impl_detail_FixedString_c_str_65_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_65_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_65_1

// @f4 0x142618a70
namespace ns_bnet_impl_detail_FixedString_c_str_96_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_96_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_96_1

// @f4 0x142618a80
namespace ns_bnet_impl_detail_FixedString_data_char_65 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_char_65(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_char_65

// @f4 0x142618a90
void bnet_impl_detail_FixedString_vFormat_65_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_65_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_65_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x142618ac0
namespace ns_bnet_impl_detail_FixedString_reserve_char_65 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x41.
void bnet_impl_detail_FixedString_reserve_char_65(Bytes* bytes, size_t count)
{
    if (count > 0x41) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_65

// @f4 0x142618c40
namespace ns_bnet_impl_detail_FixedString_vFormat_65_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x41];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x40);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_65(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_65(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_65_1

// @f4 0x14261adf0
namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1_2 {
// src: PC_PDB_2019 0x142594330 (Append) -- copy constructor of the bnet fixed string: clears, then appends the source text.
namespace bnet { namespace _impl {
template <class T> class StdAllocator;
namespace _detail {
template <class T, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);
    const T* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
private:
    void Append(const T* text, unsigned __int64 length);
    std::vector<T> m_heap;
    volatile unsigned __int64 m_length;
    T m_inline[N];
};

template <class T, int N, int A, int B, class Alloc>
FixedString<T, N, A, B, Alloc>::FixedString(const FixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}

template FixedString<char, 10, 1, 1, StdAllocator<char> >::FixedString(const FixedString<char, 10, 1, 1, StdAllocator<char> >&);
} } }
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1_2

// @f4 0x14261ae50
namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_2 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_2

// @f4 0x14261bf60
void bnet_impl_detail_FixedString_Append_char_128(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_char_128(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_128(apThis);
	return apThis;
}

// @f4 0x14261e8a0
namespace ns_bnet_impl_detail_FixedString_append_128_uint64 {
void bnet_impl_detail_FixedString_Append_128_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_128_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_128_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_128_uint64

// @f4 0x14261f1a0
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_256_uint64 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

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

}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_256_uint64

// @f4 0x14261f3e0
namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_256 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* storage);

struct BufferRange
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void bnet_impl_detail_FixedString_dtor_wchar_t_256();
};

void BufferRange::bnet_impl_detail_FixedString_dtor_wchar_t_256()
{
    if (begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(begin);
        begin = 0;
        end = 0;
        allocationEnd = 0;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_wchar_t_256

// @f4 0x142620160
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_char_256 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_char_256()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_char_256

// @f4 0x142620b30
namespace ns_bnet_impl_detail_FixedString_resize_char_256 {
extern "C" void* memcpy(void* dst, const void* src, size_t n);
extern "C" void* memset(void* dst, int value, size_t n);

namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std {
template <class T, class Allocator>
class vector
{
public:
    void resize(size_t newSize);
    size_t capacity() const { return end - first; }

    T* first;           // 0x00
    T* last;            // 0x08
    T* end;             // 0x10
};
}

// A byte string that keeps its first 0xff characters in an inline buffer until it outgrows it.
class SmallString
{
public:
    void bnet_impl_detail_FixedString_resize_char_256(size_t length);

    std::vector<char, bnet::_impl::StdAllocator<char> > heap;   // 0x00
    size_t length;                                              // 0x18
    char buffer[0x100];                                         // 0x20
};

void SmallString::bnet_impl_detail_FixedString_resize_char_256(size_t newLength)
{
    if (heap.capacity())
    {
        heap.resize(newLength + 1);
        length = newLength;
        return;
    }
    if (newLength > 0xff)
    {
        heap.resize(newLength + 1);
        memcpy(heap.first, buffer, length + 1);
        length = newLength;
        return;
    }
    if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
        length = newLength;
        return;
    }
    buffer[newLength] = 0;
    length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_char_256

// @f4 0x142621fd0
namespace ns_bnet_impl_detail_FixedString_dtor_char_300 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_300(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_300

// @f4 0x142622000
namespace ns_bnet_impl_detail_FixedString_dtor_char_33 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_33(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_33

// @f4 0x142622030
namespace ns_bnet_impl_detail_FixedString_dtor_1000_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_1000_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_1000_0

// @f4 0x142622060
namespace ns_bnet_impl_detail_FixedString_dtor_char_70 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_70(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_70

// @f4 0x142622090
namespace ns_bnet_impl_detail_FixedString_dtor_char_200 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_200(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_200

// @f4 0x142626f90
namespace ns_bnet_impl_detail_FixedString_append_64_uint64 {
void bnet_impl_detail_FixedString_Append_64_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_64_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_64_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_64_uint64

// @f4 0x142627be0
namespace ns_bnet_impl_detail_FixedString_ctor_4048_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_4048_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_4048_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_4048_uint64

// @f4 0x142627f00
namespace ns_bnet_impl_detail_FixedString_dtor_char_4048 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_4048(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_4048

// @f4 0x1426280a0
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1_2 {
void bnet_impl_detail_FixedString_Append_wchar_t_48_1(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1_2(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    bnet_impl_detail_FixedString_Append_wchar_t_48_1(self);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_48_1_2

// @f4 0x142628390
namespace ns_bnet_impl_detail_FixedString_Append_4048_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 4047;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4048];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4048_uint64

// @f4 0x142628750
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_4048 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_4048()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_4048

// @f4 0x142628770
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4048 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4048() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4048() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4048

// @f4 0x142628780
namespace ns_bnet_impl_detail_FixedString_Reset_4048 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_4048(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_4048

// @f4 0x142628b80
namespace ns_bnet_impl_detail_FixedString_c_str_4048_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_4048_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_4048_1

// @f4 0x142628b90
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrFCF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xfcf;
}

// @f4 0x142628bb0
struct SmallBuffer
{
    uint16_t* begin;
    void* unk08;
    uint16_t* end;
    void* unk18;
    uint16_t inlineData[8];
};

uint16_t* bnet_impl_detail_FixedString_data_wchar_t_4048(SmallBuffer* container)
{
    uint16_t* begin = container->begin;
    uint16_t* end = container->end;
    if ((size_t)(end - begin) > 0)
        return begin;
    return container->inlineData;
}

// @f4 0x142628be0
namespace ns_bnet_impl_detail_FixedString_length_4048 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockE {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* bnet_impl_detail_FixedString_length_4048(OwnedBlockE* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_4048

// @f4 0x142628c30
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_4048 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};

struct FixedWideString : WideVector
{
    size_t m_size;
    wchar_t m_buffer[4048];

    void bnet_impl_detail_FixedString_resize_wchar_t_4048(size_t a_newSize);
};

void FixedWideString::bnet_impl_detail_FixedString_resize_wchar_t_4048(size_t a_newSize)
{
    if (capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 4047)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_4048

// @f4 0x14262a0b0
namespace ns_bnet_impl_detail_FixedString_Reset_33 {
struct Cls {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_impl_detail_FixedString_Reset_33(Cls* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* v = self->unk00;
    self->unk08 = v;
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_33

// @f4 0x14262b1a0
namespace ns_bnet_impl_detail_FixedString_append_1024_1 {
void bnet_impl_detail_FixedString_Append_char_1024(void* apThis);

void* bnet_impl_detail_FixedString_append_1024_1(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_1024(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1024_1

// @f4 0x14262b1c0
namespace ns_bnet_impl_detail_FixedString_append_1024_uint64 {
void bnet_impl_detail_FixedString_Append_1024_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_1024_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1024_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1024_uint64

// @f4 0x14262b1f0
void bnet_impl_detail_FixedString_vFormat_128_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_128_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_128_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x14262b240
namespace ns_bnet_impl_detail_FixedString_reserve_char_128 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x80.
void bnet_impl_detail_FixedString_reserve_char_128(Bytes* bytes, size_t count)
{
    if (count > 0x80) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_128

// @f4 0x14262b370
namespace ns_bnet_impl_detail_FixedString_vFormat_128_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x80];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_128(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_128(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_128_1

// @f4 0x14262bc20
namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1_3 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_10_1_3

// @f4 0x14262d310
namespace ns_bnet_impl_detail_FixedString_append_10_uint64 {
void bnet_impl_detail_FixedString_Append_10_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_10_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_10_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_10_uint64

// @f4 0x14262fb30
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_1_2 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_64_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_64_1_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_64_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_1_2

// @f4 0x142631d70
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_32_1_2 {
struct InlineBuffer;

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(InlineBuffer* destination, InlineBuffer* source);
void bnet_impl_detail_FixedString_Append_32_uint64(InlineBuffer* destination, const char* data, size_t size);

struct InlineBuffer
{
    char* allocationBegin;
    char* cursor;
    char* allocationEnd;
    size_t size;
    char inlineData[32];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        cursor = allocationBegin;
    }

    InlineBuffer* bnet_impl_detail_FixedString_operator_assign_char_32_1_2(InlineBuffer& source);
};

InlineBuffer* InlineBuffer::bnet_impl_detail_FixedString_operator_assign_char_32_1_2(InlineBuffer& source)
{
    Clear();
    if (source.allocationEnd - source.allocationBegin != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(this, &source);
        size = source.size;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_32_uint64(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_32_1_2

// @f4 0x142632b50
namespace ns_bnet_impl_detail_FixedString_append_32_uint64 {
void bnet_impl_detail_FixedString_Append_32_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_32_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_32_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_32_uint64

// @f4 0x142633900
namespace ns_bnet_impl_detail_FixedString_ctor_128_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_128_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_128_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_128_uint64

// @f4 0x1426356c0
namespace ns_bnet_impl_detail_FixedString_ctor_char_128 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_128

// @f4 0x142635b00
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_128 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_128_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_128(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_128_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_128

// @f4 0x1426387f0
namespace ns_bnet_impl_detail_FixedString_dtor_char_20 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_20(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_20

// @f4 0x142638820
namespace ns_bnet_impl_detail_FixedString_dtor_char_14 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_14(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_14

// @f4 0x142638b60
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1024 {
// Appends text to the object's fixed string after clearing its cached state.
void bnet_impl_detail_FixedString_Append_char_1024(void* fixedString, const char* text);

struct AppendState {
    void* volatile value;
    void* volatile cachedValue;
    void* reserved10;
    void* tracker;
    bool volatile dirty;
};

AppendState* bnet_impl_detail_FixedString_operator_assign_char_1024(AppendState* self, const char* text) {
    self->tracker = 0;
    self->dirty = false;
    self->cachedValue = self->value;
    bnet_impl_detail_FixedString_Append_char_1024(self, text);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1024

// @f4 0x14263b5e0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_1 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_10_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_10(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_10_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_1

// @f4 0x14263d000
namespace ns_bnet_impl_detail_FixedString_ctor_char_500 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<500,...>, named in the RTTI of its siblings):
// copy constructor. Starts empty, then assigns the other string's text (heap vector or 499-character inline buffer).

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<500, true, true, bnet::_impl::StdAllocator<char> > FixedString500;

// Assigns count characters to the string (unbound member of the template).
void bnet_impl_detail_FixedString_Append_500_uint64(FixedString500* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other);
        const char* c_str() const { return m_heap.capacity() != 0 ? m_heap.data() : m_local; }
        size_t length() const { return m_length; }

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<500, true, true, StdAllocator<char> >::FixedString(const FixedString& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        bnet_impl_detail_FixedString_Append_500_uint64(this, other.c_str(), other.length());
    }
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_500

// @f4 0x14263d370
namespace ns_bnet_impl_detail_FixedString_dtor_char_500 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_500(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_500

// @f4 0x14263d5d0
namespace ns_bnet_impl_detail_FixedString_Append_500_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 499;
    }

    void bnet_impl_detail_FixedString_Append_500_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[500];
};

void FixedString::bnet_impl_detail_FixedString_Append_500_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_500_uint64

// @f4 0x14263e790
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_1_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_10_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_10_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_1_2

// @f4 0x14263e7e0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_512_1(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_char_512_1(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_1

// @f4 0x14263e830
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_33 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_33_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_33_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_33

// @f4 0x14263ebe0
namespace ns_bnet_impl_detail_FixedString_Append_33_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 32;
    }

    void bnet_impl_detail_FixedString_Append_33_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[33];
};

void FixedString::bnet_impl_detail_FixedString_Append_33_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_33_uint64

// @f4 0x14263f4f0
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr20(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x20;
}

// @f4 0x14263f520
namespace ns_bnet_impl_detail_FixedString_length_33 {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockF {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* bnet_impl_detail_FixedString_length_33(OwnedBlockF* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_33

// @f4 0x1426439f0
namespace ns_bnet_impl_detail_FixedString_ctor_char_2048 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_2048_uint64) is not in the symbol map, so the buffer size is unknown.
class LocalFixedString
{
public:
    LocalFixedString(const LocalFixedString& that);

private:
    void bnet_impl_detail_FixedString_Append_2048_uint64(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

LocalFixedString::LocalFixedString(const LocalFixedString& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_2048_uint64(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_2048

// @f4 0x142643a70
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_1 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_wchar_t_128(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW128 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[128];

    FixedStringW128(FixedStringW128&& other);
};

FixedStringW128::FixedStringW128(FixedStringW128&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_128(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_1

// @f4 0x142643b00
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_1_2 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + inline buffer. Neutral stand-in
// name: this instantiation's Append (bnet_impl_detail_FixedString_Append_wchar_t_128) is not in the symbol map, so the buffer size is unknown.
class FixedWString
{
public:
    FixedWString(const FixedWString& that);

private:
    void bnet_impl_detail_FixedString_Append_wchar_t_128(const wchar_t* ptr, size_t len);     // Append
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
    bnet_impl_detail_FixedString_Append_wchar_t_128(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_1_2

// @f4 0x142644300
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_2048_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_2048_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_2048_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1

// @f4 0x142644370
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1_2 {
// A text buffer with 2048 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2048];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_2048_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_2048_1_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_2048_1_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_2048_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1_2

// @f4 0x1426443c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1_3 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_2048(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_2048(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2048_1_3

// @f4 0x1426443f0
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1 {
struct FixedString128;
struct FixedString48;
void bnet_impl_detail_FixedString_Append_wchar_t_128(FixedString128*, const wchar_t*, size_t);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString* bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1(WideString* self, WideString* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(self, other);
        self->m_length = other->m_length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_128(reinterpret_cast<FixedString128*>((FixedString48*)self), other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1

// @f4 0x142644460
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1_2 {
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

    TextWriter& bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1_2(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_128(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1_2(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_128(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_128_1_2

// @f4 0x142644c70
namespace ns_bnet_impl_detail_FixedString_operator_eq_char {
// src: PDB 1.10.155 - bnet::_impl::_detail::FixedString<char,2048,1,1,bnet::_impl::StdAllocator<char> >
struct CharBuffer
{
    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10

    __int64 capacity() const { return m_capacityEnd - m_begin; }
};

struct FixedString
{
    CharBuffer m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;   // 0x18
    char m_buffer[2048];         // 0x20

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    bool operator==(const FixedString& other) const;
};

extern "C"
{
    int bnet_impl_StringUtil_Compare_char_uint64(const char* a, const char* b, size_t count);
}

// src: PDB 1.10.155 - FixedString<char,2048,1,1,StdAllocator<char> >::operator==
bool FixedString::operator==(const FixedString& other) const
{
    if (m_length == other.m_length)
    {
        if (bnet_impl_StringUtil_Compare_char_uint64(c_str(), other.c_str(), (std::min)(m_length + 1, other.m_length + 1)) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_char

// @f4 0x142644df0
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_2048_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_2048(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_2048_uint64(self, src, len);
}

// @f4 0x142645c90
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_128 {
struct WideBuffer;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(WideBuffer* buffer, size_t capacity);

struct WideBuffer
{
    wchar_t* heapBegin;
    wchar_t* heapEnd;
    wchar_t* heapCapacity;
    size_t length;
    wchar_t inlineText[128];

    void bnet_impl_detail_FixedString_resize_wchar_t_128(size_t newLength);
};

void WideBuffer::bnet_impl_detail_FixedString_resize_wchar_t_128(size_t newLength)
{
    if (static_cast<size_t>(heapCapacity - heapBegin) > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(this, newLength + 1);
        length = newLength;
    }
    else if (newLength > 127)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(this, newLength + 1);
        memcpy(heapBegin, inlineText, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(inlineText + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        inlineText[newLength] = L'\0';
        length = newLength;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_128

// @f4 0x142646640
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0 {
struct bnet_impl_detail_FixedString_operator_assign_char_256_0;
void bnet_impl_detail_FixedString_Append_char_256_0(bnet_impl_detail_FixedString_operator_assign_char_256_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_char_256_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_char_256_0();
};

bnet_impl_detail_FixedString_operator_assign_char_256_0::bnet_impl_detail_FixedString_operator_assign_char_256_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0

// @f4 0x1426466b0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_256 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_256_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_256_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_256

// @f4 0x1426466e0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_256_2 {
void bnet_impl_detail_FixedString_Append_char_256(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_char_256(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_256(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_char_256_2

// @f4 0x142647f90
namespace ns_bnet_impl_detail_FixedString_ctor_49_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_49_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_49_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_49_uint64

// @f4 0x142647fd0
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_256_1 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
};

class bnet_impl_detail_FixedString_ctor_wchar_t_256;
void bnet_impl_detail_FixedString_Append_wchar_t_256_1(bnet_impl_detail_FixedString_ctor_wchar_t_256* self, const wchar_t* text);

class bnet_impl_detail_FixedString_ctor_wchar_t_256
{
public:
    bnet_impl_detail_FixedString_ctor_wchar_t_256(const wchar_t* text);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    wchar_t m_buffer[1];    // +0x20
};

bnet_impl_detail_FixedString_ctor_wchar_t_256::bnet_impl_detail_FixedString_ctor_wchar_t_256(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.Clear();
    bnet_impl_detail_FixedString_Append_wchar_t_256_1(this, text);
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_256_1

// @f4 0x142648020
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_49 {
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
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_49

// @f4 0x1426483a0
namespace ns_bnet_impl_detail_FixedString_dtor_char_49 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_49(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_49

// @f4 0x1426483d0
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_49 {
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

    TextWriter& bnet_impl_detail_FixedString_operator_assign_wchar_t_49(const WideText& text);
};

void bnet_impl_detail_FixedString_Append_wchar_t_49(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::bnet_impl_detail_FixedString_operator_assign_wchar_t_49(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    bnet_impl_detail_FixedString_Append_wchar_t_49(this, text.Data(), length);
    return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_49

// @f4 0x1426485a0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_256 {
void bnet_impl_detail_FixedString_Append_wchar_t_256_1(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_wchar_t_256(void* apThis)
{
	bnet_impl_detail_FixedString_Append_wchar_t_256_1(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_256

// @f4 0x1426485c0
namespace ns_bnet_impl_detail_FixedString_Append_49_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 48;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[49];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_49_uint64

// @f4 0x1426487b0
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_256_1 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_wchar_t_256_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_wchar_t_256_1(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_wchar_t_256_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_256_1

// @f4 0x142648dd0
namespace ns_bnet_impl_detail_FixedString_capacity_49_1 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr30(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x30;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_49_1

// @f4 0x142648df0
namespace ns_bnet_impl_detail_FixedString_capacity_wchar_t_49 {
// Reasoned: the last index of a 16-bit array (begin at 0x00, end at 0x10), or 0x30 when empty.
struct bnet_impl_detail_FixedString_capacity_49_1_Array
{
    int64_t bnet_impl_detail_FixedString_capacity_49_1() const;

    uint16_t* begin; // 0x00
    uint64_t  unk08;
    uint16_t* end;   // 0x10
};

int64_t bnet_impl_detail_FixedString_capacity_49_1_Array::bnet_impl_detail_FixedString_capacity_49_1() const
{
    int64_t count = end - begin;
    if (count)
        return count - 1;
    return 0x30;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_wchar_t_49

// @f4 0x142649610
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_49 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 48-char inline buffer.
// Neutral stand-in name: this instantiation is not in the symbol map.
class FixedWString
{
public:
    void bnet_impl_detail_FixedString_resize_wchar_t_49(size_t newLength);       // Resize

private:
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t count);           // grows/reserves the heap storage

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[0x30];         // 0x20
};

void FixedWString::bnet_impl_detail_FixedString_resize_wchar_t_49(size_t newLength)
{
    if (m_data.capacity() > 0)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(newLength + 1);
    }
    else if (newLength > 0x30)
    {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(newLength + 1);
        memcpy(&m_data[0], m_buffer, m_length + 1);
    }
    else if (newLength > m_length)
    {
        memset(&m_buffer[m_length], 0, newLength - m_length + 1);
    }
    else
    {
        m_buffer[newLength] = 0;
    }
    m_length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_49

// @f4 0x1426501b0
namespace ns_bnet_impl_detail_FixedString_ctor_char_1100 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_1100_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_1100_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1100

// @f4 0x142650980
namespace ns_bnet_impl_detail_FixedString_Append_1100_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1099;
    }

    void bnet_impl_detail_FixedString_Append_1100_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1100];
};

void FixedString::bnet_impl_detail_FixedString_Append_1100_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1100_uint64

// @f4 0x1426511c0
namespace ns_bnet_impl_detail_FixedString_append_1100_uint64 {
void bnet_impl_detail_FixedString_Append_1100_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_1100_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1100_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1100_uint64

// @f4 0x142652260
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_0_2 {
struct bnet_impl_detail_FixedString_ctor_char_512;
void bnet_impl_detail_FixedString_Append_char_512(bnet_impl_detail_FixedString_ctor_char_512* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_ctor_char_512
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_ctor_char_512();
};

bnet_impl_detail_FixedString_ctor_char_512::bnet_impl_detail_FixedString_ctor_char_512() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_512(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_0_2

// @f4 0x14265d440
extern void bnet_impl_detail_FixedString_Append_char_64(void* string, const char* suffix);
// src: reasoned name; callee diagnostic identifies FixedString append operation.
void* AppendFixedStringAndReturn(void* string, const char* suffix)
{
    bnet_impl_detail_FixedString_Append_char_64(string, suffix);
    return string;
}

// @f4 0x142664da0
namespace ns_bnet_impl_detail_FixedString_ctor_64_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Storage
{
    Storage() { memset(this, 0, offsetof(Storage, local) + sizeof(local)); current = begin; }
    ~Storage()
    {
        if (begin)
            bnet_impl_detail_ToValue_ctor_helper(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    size_t length;      // 0x18
    char local[1];      // 0x20
};

struct DynFixedStringCopy : Storage
{
    DynFixedStringCopy(const DynFixedStringCopy& other);
    void Append(const char* text, size_t length);

    size_t size() const { return length; }
    size_t capacity() const { return limit - begin; }
    const char& operator[](size_t pos) const { return begin[pos]; }
    const char* c_str() const { return capacity() ? &(*this)[0] : local; }
};

DynFixedStringCopy::DynFixedStringCopy(const DynFixedStringCopy& other)
{
    length = 0;
    local[0] = 0;
    current = begin;
    Append(other.c_str(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_64_0

// @f4 0x1426653a0
namespace ns_bnet_impl_detail_FixedString_dtor_64_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_64_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_64_0

// @f4 0x1426656c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_64_0 {
// A text buffer with 64 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[64];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_64_0(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_64_0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_64_0(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_64_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_64_0

// @f4 0x142666530
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_64_0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_64_0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_64_0() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_64_0

// @f4 0x142666560
namespace ns_bnet_impl_detail_FixedString_Reset_64_0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_64_0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_64_0

// @f4 0x142666b70
namespace ns_bnet_impl_detail_FixedString_append_40_uint64 {
void bnet_impl_detail_FixedString_Append_40_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_40_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_40_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_40_uint64

// @f4 0x142666b90
void bnet_impl_detail_FixedString_Append_64_0(void* apThis);

void* bnet_impl_detail_FixedString_append_64_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_64_0(apThis);
	return apThis;
}

// @f4 0x142667990
namespace ns_bnet_impl_detail_FixedString_ctor_char_2000_1_2 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_2000_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_2000_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_2000_1_2

// @f4 0x142667f40
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2000_1_2 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_2000_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_2000_1_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_2000_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_2000_1_2

// @f4 0x1426685c0
namespace ns_bnet_impl_detail_FixedString_append_2000_uint64 {
void bnet_impl_detail_FixedString_Append_2000_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_2000_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_2000_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_2000_uint64

// @f4 0x142670430
namespace ns_bnet_impl_detail_FixedString_ctor_char_33_1 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_33_uint64) is not in the symbol map, so the buffer size is unknown.
class LocalFixedString
{
public:
    LocalFixedString(const LocalFixedString& that);

private:
    void bnet_impl_detail_FixedString_Append_33_uint64(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

LocalFixedString::LocalFixedString(const LocalFixedString& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_33_uint64(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_33_1

// @f4 0x1426704d0
namespace ns_bnet_impl_detail_FixedString_ctor_char_200 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString200 {
    StringHeapStorage heap;
    size_t length;
    char local[200];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_200_uint64(const char*, size_t);
    InlineString200(const InlineString200& other);
};

// src: reasoned from inline character capacity and string append
InlineString200::InlineString200(const InlineString200& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_200_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_200

// @f4 0x1426715f0
namespace ns_bnet_impl_detail_FixedString_Append_200_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 199;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[200];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_200_uint64

// @f4 0x142671c60
namespace ns_bnet_impl_detail_FixedString_Reset_200 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_200(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_200

// @f4 0x142672ca0
namespace ns_bnet_impl_detail_FixedString_dtor_50_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_50_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_50_0

// @f4 0x1426732c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_1 {
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, void*, void*);

void* bnet_impl_detail_FixedString_operator_assign_char_256_0_1(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256_0_1

// @f4 0x1426732f0
namespace ns_bnet_impl_detail_FixedString_operator_assign_50_0 {
// A text buffer with 50 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[50];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_50_0(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_50_0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_50_0(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_50_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_50_0

// @f4 0x142673340
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_80 {
// A text buffer with 80 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[80];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_80_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_80(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_80(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_80_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_80

// @f4 0x142673390
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_200 {
// A text buffer with 200 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[200];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_200_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_200(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_200(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_200_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_200

// @f4 0x142674230
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_50_0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_50_0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_50_0() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_50_0

// @f4 0x142674240
namespace ns_bnet_impl_detail_FixedString_Reset_50_0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_50_0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_50_0

// @f4 0x142674470
namespace ns_bnet_impl_detail_FixedString_c_str_50_0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_50_0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_50_0

// @f4 0x142674480
namespace ns_bnet_impl_detail_FixedString_capacity_50_0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr31(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x31;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_50_0

// @f4 0x1426744b0
namespace ns_bnet_impl_detail_FixedString_length_50_0 {
// bnet_impl_detail_FixedString_length_50_0: 8-byte field getter at offset 0x18.
// src: reasoned â€” plain qword getter shape.
struct Self {
    long long f00, f08, f10;
    long long value;
};

long long bnet_impl_detail_FixedString_length_50_0(Self* self) {
    return self->value;
}
}   // namespace ns_bnet_impl_detail_FixedString_length_50_0

// @f4 0x142674b10
namespace ns_bnet_impl_detail_FixedString_ctor_char_4096 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_4096(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_4096(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_4096

// @f4 0x1426751f0
namespace ns_bnet_impl_detail_FixedString_dtor_char_4000 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_4000(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_4000

// @f4 0x142675280
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4096 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_4096(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_4096(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4096

// @f4 0x1426752b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1800_1_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_1800_0(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_1800_0(this); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1800_1_2

// @f4 0x1426752e0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_1800_0 {
void bnet_impl_detail_FixedString_Append_char_1800_0(void* apThis);

void* bnet_impl_detail_FixedString_operator_add_assign_1800_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_1800_0(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_1800_0

// @f4 0x142675510
namespace ns_bnet_impl_detail_FixedString_Append_char_1800_0 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_1800_0_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_1800_0(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_1800_0_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_1800_0

// @f4 0x142675580
namespace ns_bnet_impl_detail_FixedString_Append_4000_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 3999;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[4000];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4000_uint64

// @f4 0x142675d80
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4000 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4000() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4000() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_4000

// @f4 0x142676610
namespace ns_bnet_impl_detail_FixedString_append_1800_0 {
void bnet_impl_detail_FixedString_Append_1800_0_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_1800_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1800_0_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1800_0

// @f4 0x142676630
void bnet_impl_detail_FixedString_Append_4000_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_4000_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_4000_uint64(apThis);
	return apThis;
}

// @f4 0x142676720
void bnet_impl_detail_FixedString_vFormat_1800_0(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_1800_0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_1800_0(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x142676900
namespace ns_bnet_impl_detail_FixedString_reserve_1800_0 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 0x708 bytes.
// src: PC_PDB_2019 0x142676900
void ReserveWithLog(Buf* s, uint64_t count) {
    if (count <= 0x708) return;
    if ((s->end - s->first) != 0 && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_1800_0

// @f4 0x142676a10
namespace ns_bnet_impl_detail_FixedString_vFormat_1800_0 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x708];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x707);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_1800_0(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_1800_0(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_1800_0

// @f4 0x142677380
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_20 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_20() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_20() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_20

// @f4 0x142677390
namespace ns_bnet_impl_detail_FixedString_Reset_20 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_20(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_20

// @f4 0x1426773b0
namespace ns_bnet_impl_detail_FixedString_c_str_20_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_20_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_20_1

// @f4 0x1426773c0
namespace ns_bnet_impl_detail_FixedString_capacity_20_1 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr13(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x13;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_20_1

// @f4 0x1426773e0
namespace ns_bnet_impl_detail_FixedString_data_char_20 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_data_char_20(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_data_char_20

// @f4 0x1426773f0
namespace ns_bnet_impl_detail_FixedString_format_20_1 {
void bnet_impl_detail_FixedString_vFormat_20_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_20_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_20_1(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_20_1

// @f4 0x142677420
namespace ns_bnet_impl_detail_FixedString_reserve_char_20 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x14.
void bnet_impl_detail_FixedString_reserve_char_20(Bytes* bytes, size_t count)
{
    if (count > 0x14) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_20

// @f4 0x1426774b0
namespace ns_bnet_impl_detail_FixedString_vFormat_20_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x14];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x13);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_20(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_20(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_20_1

// @f4 0x14267dbb0
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_2000_1 {
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(void* dst, void* src);
void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW2000 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[2000];

    FixedStringW2000(FixedStringW2000&& other);
};

FixedStringW2000::FixedStringW2000(FixedStringW2000&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(this, &other);
        length = other.length;
    } else {
        bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_2000_1

// @f4 0x14267dc40
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_2000_1_2 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct GrowingBuffer
{
    GrowingBuffer() : first(0), last(0), end(0) {}
    ~GrowingBuffer();

    void* first;
    void* last;
    void* end;
};

struct Buf;
void bnet_impl_detail_FixedString_Append_wchar_t_2000_1(Buf* state, void* arg);

struct Buf
{
    __forceinline Buf(void* arg) : unk18(0), unk20(0)
    {
        buffer.last = buffer.first;
        bnet_impl_detail_FixedString_Append_wchar_t_2000_1(this, arg);
    }

    GrowingBuffer buffer;
    void* unk18;
    unsigned short unk20;
};

Buf* bnet_impl_detail_FixedString_ctor_wchar_t_2000_1_2(Buf* state, void* arg)
{
    state->Buf::Buf(arg);
    return state;
}

}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_2000_1_2

// @f4 0x14267e470
namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1_2 {
void bnet_impl_detail_FixedString_Append_wchar_t_4048_1(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1_2(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    bnet_impl_detail_FixedString_Append_wchar_t_4048_1(self);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_wchar_t_4048_1_2

// @f4 0x14267e6d0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_2000 {
namespace bnet {
namespace _impl {
namespace _detail {

// Callee bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64 logs "Appending FixedString with nullptr" with inline capacity 2000 wchar_t elements.
struct FixedStringW2000 {
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(const wchar_t* data, size_t count);

    size_t Capacity() const {
        return end - begin;
    }

    size_t Length() const {
        return len;
    }

    const wchar_t* Data() const {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& operator+=(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::operator+=(const FixedStringW2000& other) {
    bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_2000

// @f4 0x14267eea0
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_2000_1 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* str);
void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_wchar_t_2000_1(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_wchar_t(src);
    bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(self, src, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_2000_1

// @f4 0x14267ff70
namespace ns_bnet_impl_detail_FixedString_resize_char_1500 {
// Heap storage used once the text outgrows the inline buffer.
struct ByteVector
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t count);
};

// Text buffer with 1500 inline bytes and a heap fallback.
struct InlineTextBuffer
{
    ByteVector heap;
    size_t length;
    char local[1500];

    void bnet_impl_detail_FixedString_resize_char_1500(size_t newLength);
};

// Sets the text length, zero-filling new bytes and moving to the heap when the inline buffer is too small.
void InlineTextBuffer::bnet_impl_detail_FixedString_resize_char_1500(size_t newLength)
{
    if (heap.Capacity() != 0)
    {
        heap.std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        length = newLength;
    }
    else if (newLength > sizeof(local) - 1)
    {
        heap.std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        memcpy(heap.first, local, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(local + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        local[newLength] = 0;
        length = newLength;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_char_1500

// @f4 0x142681880
namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor {
void bnet_impl_detail_FixedString_Append_4_0(void*, void*, void*);

void* bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_4_0(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426818b0
namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64 {
struct bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64;
void bnet_impl_detail_FixedString_Append_4_0(bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64();
};

bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64::bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_4_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_char_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x1426818f0
namespace ns_bnet_impl_detail_FixedString_ctor_32_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_32_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_32_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_32_uint64

// @f4 0x142681930
namespace ns_bnet_impl_detail_FixedString_ctor_64_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_64_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_64_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_64_uint64

// @f4 0x142681de0
namespace ns_bnet_impl_detail_FixedString_dtor_6000_0 {
typedef void (*FreeFunction)(void* memory);

extern FreeFunction bnet_impl_detail_ToValue_ctor_helper_address;  // installed memory release hook

// Vector-like buffer: begin, end and capacity end.
struct Buffer
{
    void* first;
    void* last;    // 0x08
    void* end;     // 0x10

    void bnet_impl_detail_FixedString_dtor_6000_0();
};

// Releases the storage through the installed hook and empties the buffer.
void Buffer::bnet_impl_detail_FixedString_dtor_6000_0()
{
    if (first)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_6000_0

// @f4 0x142681ff0
namespace ns_bnet_impl_detail_FixedString_operator_assign_4_0 {
extern "C" void bnet_impl_detail_FixedString_Append_4_0(void* dst, const char* src, void* ptr);

struct Base {
    uint8_t pad00[0x8];
    void* ptr;
};

struct MoveObj : Base {
    char buf[8];

    MoveObj* MoveConstruct(MoveObj* rhs);
};

// Move-constructs by zeroing destination, transferring payload via bnet_impl_detail_FixedString_Append_4_0, and clearing source.
// src: reasoned name
MoveObj* MoveObj::MoveConstruct(MoveObj* rhs) {
    ptr = 0;
    buf[0] = 0;
    bnet_impl_detail_FixedString_Append_4_0(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_4_0

// @f4 0x142682040
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0_3 {
struct bnet_impl_detail_FixedString_operator_assign_char_512_0_2;
void bnet_impl_detail_FixedString_Append_char_512(bnet_impl_detail_FixedString_operator_assign_char_512_0_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_detail_FixedString_operator_assign_char_512_0_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_detail_FixedString_operator_assign_char_512_0_2();
};

bnet_impl_detail_FixedString_operator_assign_char_512_0_2::bnet_impl_detail_FixedString_operator_assign_char_512_0_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_512(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_0_3

// @f4 0x142682e70
// Always false (a trivial override).
bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_4_0()
{
    return false;
}

// @f4 0x142683c60
namespace ns_bnet_impl_detail_FixedString_reserve_4_0 {
// Global state consulted before the notice is emitted.  src: executable data symbols
extern void*  bnet_Logger_s_logFct;
extern int    bnet_Logger_s_minSeverity;
extern int    bnet_Logger_s_maxDetail;
extern char   str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern char   str_FixedString_size_exceeded_original_capac;
extern char   str_ENABLE_OVERFLOW_is_not_enabled_the_strin;

// Stand-in for the owning object; this arrives in rcx.  src: calling convention
struct LogTarget {
    void bnet_impl_detail_FixedString_reserve_4_0(uint64_t count);
};

// Emits the notice.  src: callee named in the pack
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* fmt, const void* arg);

void LogTarget::bnet_impl_detail_FixedString_reserve_4_0(uint64_t count)
{
    if (count <= 4)
        return;
    int level = bnet_Logger_s_minSeverity;
    if (bnet_Logger_s_logFct == 0)
        return;
    if (level <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, &str_FixedString_size_exceeded_original_capac);
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, &str_ENABLE_OVERFLOW_is_not_enabled_the_strin);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_4_0

// @f4 0x142683cf0
namespace ns_bnet_impl_detail_FixedString_reserve_char_64 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x40.
void bnet_impl_detail_FixedString_reserve_char_64(Bytes* bytes, size_t count)
{
    if (count > 0x40) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_64

// @f4 0x142684060
namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& right);
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString
{
    void Append(const char* text, size_t length);

    DynFixedString() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString(DynFixedString&& other);

    void Clear() throw()
    {
        count = 0;
        buf[0] = 0;
        buffer.last = buffer.first;
    }

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142684060 (stand-in name)
DynFixedString::DynFixedString(DynFixedString&& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    if (other.buffer.end - other.buffer.first != 0)
    {
        buffer = (std::vector<char, bnet::_impl::StdAllocator<char> >&&)other.buffer;
        count = other.count;
    }
    else
    {
        Append(other.buf, other.count);
    }
    other.Clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1

// @f4 0x1426840f0
namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class DynFixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[4000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue4000 : public DynFixedString {
public:
    InlineStringValue4000(const InlineStringValue4000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue4000::InlineStringValue4000(const InlineStringValue4000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1_2

// @f4 0x142684150
namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1_3 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_4000_0(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_4000_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_4000_1_3

// @f4 0x142684440
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4000_1 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_4000_0_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_4000_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_4000_0_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4000_1

// @f4 0x1426844b0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4000_1_2 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_4000_0_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_detail_FixedString_operator_assign_char_4000_1_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_detail_FixedString_operator_assign_char_4000_1_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_4000_0_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_4000_1_2

// @f4 0x142684600
namespace ns_bnet_impl_detail_FixedString_Append_char_4000_0 {
struct FixedString;
struct Logger;
extern Logger* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t severity, const char* channel, const char* message, ...);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_4000_0_uint64(FixedString* destination, const char* text, size_t length);

void bnet_impl_detail_FixedString_Append_char_4000_0(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        {
            return bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
    else
    {
        bnet_impl_detail_FixedString_Append_4000_0_uint64(destination, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_4000_0

// @f4 0x1426849b0
void bnet_impl_detail_FixedString_Append_char_4000_0(void* apThis);

void* bnet_impl_detail_FixedString_append_4000_1_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_4000_0(apThis);
	return apThis;
}

// @f4 0x1426849d0
namespace ns_bnet_impl_detail_FixedString_append_4000_0_uint64 {
void bnet_impl_detail_FixedString_Append_4000_0_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_4000_0_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_4000_0_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_4000_0_uint64

// @f4 0x142686120
namespace ns_bnet_impl_detail_FixedString_dtor_char_37 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_37(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_37

// @f4 0x1426867f0
namespace ns_bnet_impl_detail_FixedString_Reset_37 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_37(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_37

// @f4 0x1426885f0
namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_3 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove;
extern void bnet_impl_detail_FixedString_Append_32_0_uint64(FixedStringMove* self, const char* s, size_t n);

class FixedStringMove {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove(FixedStringMove&& other);
    FixedStringMove() : heap(), len(0) {}
};

// bnet_impl_detail_FixedString_ctor_32_0 is the move constructor of the 32-character fixed string.
FixedStringMove::FixedStringMove(FixedStringMove&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_32_0_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_3

// @f4 0x142688680
namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_4 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_32_0(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_32_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_32_1_4

// @f4 0x142688c40
namespace ns_bnet_impl_detail_FixedString_dtor_32_0 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_32_0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_32_0

// @f4 0x142688fb0
namespace ns_bnet_impl_detail_FixedString_operator_assign_32_0 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_32_0_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_32_0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_32_0_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_32_0

// @f4 0x1426891b0
namespace ns_bnet_impl_detail_FixedString_Append_char_32_0 {
struct LogChannel;
struct Logger;
struct StringBuilder;

extern Logger* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern LogChannel str_FixedString_Warning_s_Add_BNET_FIXED_STR;

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, LogChannel* channel, const char* message);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_32_0_uint64(StringBuilder* builder, const char* text, size_t length);

// Appends a C string; a null string is reported as a warning instead.
void bnet_impl_detail_FixedString_Append_char_32_0(StringBuilder* builder, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        return;
    }
    bnet_impl_detail_FixedString_Append_32_0_uint64(builder, text, bnet_impl_StringUtil_CodePointLength_char(text));
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_32_0

// @f4 0x14268cb40
namespace ns_bnet_impl_detail_FixedString_Reset_300 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_300(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_300

// @f4 0x14268e750
namespace ns_bnet_impl_detail_FixedString_ctor_char_300_1 {
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector();

    void Clear() {
        pLast = pFirst;
    }

    size_t Capacity() const {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

struct FixedString {
    CharVector kHeap;
    size_t uiLength;
    char cInlineBuf[16];

    const char* CStr() const {
        if (kHeap.Capacity() != 0) {
            return kHeap.pFirst;
        }
        return cInlineBuf;
    }

    void bnet_impl_detail_FixedString_Append_300_uint64(const char* apStr, size_t auiLen);
    FixedString(const FixedString& arOther);
};

// src: reasoned name (bnet FixedString copy constructor)
FixedString::FixedString(const FixedString& arOther) : kHeap(), uiLength(0) {
    cInlineBuf[0] = 0;
    kHeap.Clear();
    size_t uiLen = arOther.uiLength;
    bnet_impl_detail_FixedString_Append_300_uint64(arOther.CStr(), uiLen);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_300_1

// @f4 0x14268e7b0
namespace ns_bnet_impl_detail_FixedString_ctor_1000_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class LocalDynFixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[1000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue1000 : public LocalDynFixedString {
public:
    InlineStringValue1000(const InlineStringValue1000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1000::InlineStringValue1000(const InlineStringValue1000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_1000_0

// @f4 0x14268fa80
namespace ns_bnet_impl_detail_FixedString_operator_assign_16_0 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_16_0(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_16_0(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_16_0

// @f4 0x14268fad0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_300_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_300_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_300_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_300_1

// @f4 0x14268fb20
namespace ns_bnet_impl_detail_FixedString_operator_assign_1000_0 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_1000_0(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_1000_0(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_1000_0

// @f4 0x142690f50
namespace ns_bnet_impl_detail_FixedString_Append_300_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 299;
    }

    void bnet_impl_detail_FixedString_Append_300_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[300];
};

void FixedString::bnet_impl_detail_FixedString_Append_300_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_300_uint64

// @f4 0x1426917a0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_1000_0 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_1000_0() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_1000_0() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_1000_0

// @f4 0x1426917b0
namespace ns_bnet_impl_detail_FixedString_Reset_1000_0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_1000_0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_1000_0

// @f4 0x142694bc0
namespace ns_bnet_impl_detail_FixedString_format_512_0 {
void bnet_impl_detail_FixedString_vFormat_512_0(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_512_0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_512_0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_512_0

// @f4 0x142694f10
namespace ns_bnet_impl_detail_FixedString_vFormat_512_0 {
int bnet_impl_StringUtil_vsnprintf(char* buffer, uint64_t size, const char* format, void* args);

class FormatBuffer
{
public:
    int bnet_impl_detail_FixedString_vFormat_512_0(const char* format, void* args);

    uint64_t unknown00;     // 0x00
    uint64_t length;        // 0x08
    char text[0x200];       // 0x10
};

int FormatBuffer::bnet_impl_detail_FixedString_vFormat_512_0(const char* format, void* args)
{
    int count = bnet_impl_StringUtil_vsnprintf(0, 0, format, args);
    if (count < 0)
        return count;
    count = bnet_impl_StringUtil_vsnprintf(text, sizeof(text), format, args);
    if (count >= 0)
    {
        uint64_t written = count;
        if (written <= 0x1ff)
        {
            length = written;
            return count;
        }
    }
    length = 0x1ff;
    return -1;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_512_0

// @f4 0x142695920
namespace ns_bnet_impl_detail_FixedString_dtor_char_16 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_16(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_16

// @f4 0x1426965e0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_16 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_16() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_16() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_16

// @f4 0x1426965f0
namespace ns_bnet_impl_detail_FixedString_Reset_16 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_16(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_16

// @f4 0x142696bb0
namespace ns_bnet_impl_detail_FixedString_append_50_uint64 {
void bnet_impl_detail_FixedString_Append_50_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_50_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_50_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_50_uint64

// @f4 0x142696df0
void bnet_impl_detail_FixedString_vFormat_16_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_16_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_16_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x142697000
namespace ns_bnet_impl_detail_FixedString_reserve_char_16 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x10.
void bnet_impl_detail_FixedString_reserve_char_16(Bytes* bytes, size_t count)
{
    if (count > 0x10) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_16

// @f4 0x1426971c0
namespace ns_bnet_impl_detail_FixedString_vFormat_16_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x10];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_16(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_16(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_16_1

// @f4 0x142698970
namespace ns_bnet_impl_detail_FixedString_format_wchar_t_4048 {
void bnet_impl_detail_FixedString_vFormat_wchar_t_4048(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_wchar_t_4048(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_wchar_t_4048(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_wchar_t_4048

// @f4 0x1426989a0
namespace ns_bnet_impl_detail_FixedString_reserve_wchar_t {
uint64_t std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(uint64_t, uint64_t);
uint64_t bnet_Logger_Log_bnet_BdkMemoryLogT(uint32_t, uint64_t, uint64_t);

extern uint64_t bnet_Logger_s_logFct;
extern unsigned char str_vector_T_too_long[];
extern uint32_t bnet_Logger_s_minSeverity;
extern uint32_t bnet_Logger_s_maxDetail;
extern unsigned char str_FixedString_size_exceeded_original_capac[];
extern unsigned char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint64_t field10;
};

void bnet_impl_detail_FixedString_reserve_wchar_t(const ObservedLayout1* typed1, uint64_t arg2)
{
    if (!(arg2 <= 0xfd0)) {
        const uint64_t value231 = bnet_Logger_s_logFct;
        if (!(value231 == 0)) {
            const uint32_t value391 = bnet_Logger_s_minSeverity;
            if (!(static_cast<int32_t>(value391) > static_cast<int32_t>(4))) {
                const uint32_t value481 = bnet_Logger_s_maxDetail;
                if (!(static_cast<int32_t>(value481) < static_cast<int32_t>(0))) {
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, reinterpret_cast<uintptr_t>(str_FixedString_Warning_s_Add_BNET_FIXED_STR), reinterpret_cast<uintptr_t>(str_FixedString_size_exceeded_original_capac));
                }
            }
        }
        const uint64_t value811 = typed1->field10;
        const uint64_t value851 = typed1->field0;
        if (!(static_cast<uint64_t>((static_cast<int64_t>((value811 - value851)) >> 1)) >= arg2)) {
            if (!(arg2 <= 0x7fffffffffffffffULL)) {
                std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
            } else {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(reinterpret_cast<uintptr_t>(typed1), arg2);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_wchar_t

// @f4 0x142698a80
namespace ns_bnet_impl_detail_FixedString_vFormat_wchar_t_4048 {
// Formats into a caller buffer of count characters (count 0 only measures).
int bnet_impl_StringUtil_vsnwprintf(wchar_t* buffer, size_t count, const wchar_t* format, va_list args);

struct WideFixedString
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
    size_t length;
    wchar_t local[0xfd0];

    size_t Capacity() const { return end - first; }
    size_t MaxLength() const { return Capacity() != 0 ? Capacity() - 1 : 0xfcf; }
    wchar_t* Data() { return Capacity() != 0 ? first : local; }

    void bnet_impl_detail_FixedString_reserve_wchar_t(size_t count);
    int bnet_impl_detail_FixedString_vFormat_wchar_t_4048(const wchar_t* format, va_list args);
};

int WideFixedString::bnet_impl_detail_FixedString_vFormat_wchar_t_4048(const wchar_t* format, va_list args)
{
    int result = bnet_impl_StringUtil_vsnwprintf(0, 0, format, args);
    if (result >= 0)
    {
        size_t required = result;
        if (required > MaxLength())
        {
            bnet_impl_detail_FixedString_reserve_wchar_t(required + 1);
        }
        result = bnet_impl_StringUtil_vsnwprintf(Data(), MaxLength() + 1, format, args);
        if (result >= 0 && static_cast<size_t>(result) <= MaxLength())
        {
            length = result;
        }
        else
        {
            length = MaxLength();
            result = -1;
        }
    }
    return result;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_wchar_t_4048

// @f4 0x14269a390
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1

// @f4 0x14269a420
namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1_2 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_256(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_256(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_256_1_2

// @f4 0x14269ada0
namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048_2 {
namespace bnet
{
namespace _impl
{
namespace _detail
{

// Callee bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64 logs "Appending FixedString with nullptr"
// and appends count wchar_t elements from data to this string.
extern "C" void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(struct FixedStringW2000* apString, const wchar_t* apData, size_t uiCount);

struct FixedStringW2000
{
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    size_t Capacity() const
    {
        return end - begin;
    }

    size_t Length() const
    {
        return len;
    }

    const wchar_t* Data() const
    {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048_2(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048_2(const FixedStringW2000& other)
{
    bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(this, other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace ns_bnet_impl_detail_FixedString_operator_add_assign_wchar_t_4048_2

// @f4 0x14269c1f0
void bnet_impl_detail_FixedString_Append_char_256(void* apThis);

void* bnet_impl_detail_FixedString_append_256_1(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_256(apThis);
	return apThis;
}

// @f4 0x14269c210
namespace ns_bnet_impl_detail_FixedString_append_256_uint64 {
void bnet_impl_detail_FixedString_Append_256_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_256_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_256_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_256_uint64

// @f4 0x14269c230
namespace ns_bnet_impl_detail_FixedString_append_96_uint64 {
void bnet_impl_detail_FixedString_Append_96_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_96_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_96_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_96_uint64

// @f4 0x14269e2e0
namespace ns_bnet_impl_detail_FixedString_ctor_256_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_256_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_256_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_256_uint64

// @f4 0x14269e9f0
namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_256 {
// Always true (a trivial override).
bool bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_256()
{
    return true;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsOverflowEnabled_wchar_t_256

// @f4 0x14269eca0
namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_256 {
// A wide string kept in a fixed inline buffer until it outgrows it, then in a heap vector.  src: reasoned name
class DynFixedWString {
public:
    enum { kInlineCapacity = 256 };

    void Resize(size_t length);

    std::vector<wchar_t> heap;
    size_t currentLength;
    wchar_t inlineBuffer[kInlineCapacity];
};

// Resizes the heap buffer (std::vector<wchar_t>::resize).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(std::vector<wchar_t>* buffer, size_t count);

// Sets the length, moving the text to the heap once it no longer fits inline.  src: reasoned name
void DynFixedWString::Resize(size_t length)
{
    if (heap.capacity() > 0) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(&heap, length + 1);
    } else if (length > kInlineCapacity - 1) {
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(&heap, length + 1);
        memcpy(&heap[0], inlineBuffer, currentLength + 1);
    } else if (length > currentLength) {
        memset(&inlineBuffer[currentLength], 0, length - currentLength + 1);
    } else {
        inlineBuffer[length] = 0;
    }
    currentLength = length;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_wchar_t_256

// @f4 0x14269f300
namespace ns_bnet_impl_detail_FixedString_Append_1000_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 999;
    }

    void bnet_impl_detail_FixedString_Append_1000_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1000];
};

void FixedString::bnet_impl_detail_FixedString_Append_1000_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1000_uint64

// @f4 0x1426a06b0
namespace ns_bnet_impl_detail_FixedString_append_1000_uint64 {
void bnet_impl_detail_FixedString_Append_1000_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_1000_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1000_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1000_uint64

// @f4 0x1426a8dc0
namespace ns_bnet_impl_detail_FixedString_ctor_16_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_16_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_16_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_16_uint64

// @f4 0x1426a8e00
namespace ns_bnet_impl_detail_FixedString_ctor_char_300_1_2 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_300_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_300_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_300_1_2

// @f4 0x1426a8e90
namespace ns_bnet_impl_detail_FixedString_ctor_char_20 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<20,...>, named in the RTTI of its siblings):
// move constructor. A string longer than the 19-character inline buffer lives in the vector and is moved over;
// a short one is copied out of the inline buffer. The source is left empty.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        typedef T value_type;
        typedef T* pointer;
        typedef const T* const_pointer;
        typedef T& reference;
        typedef const T& const_reference;
        typedef size_t size_type;
        typedef ptrdiff_t difference_type;

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > FixedString20;

// Assigns count characters to the string (unbound member of the template).
void bnet_impl_detail_FixedString_Append_20_uint64(FixedString20* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<20, true, true, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        if (other.m_heap.capacity() != 0)
        {
            m_heap = std::move(other.m_heap);
            m_length = other.m_length;
        }
        else
        {
            bnet_impl_detail_FixedString_Append_20_uint64(this, other.m_local, other.m_length);
        }
        other.m_length = 0;
        other.m_local[0] = 0;
        other.m_heap.clear();
    }
}
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_20

// @f4 0x1426a8f20
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

struct DynFixedString { void Append(const char* s, size_t n); };

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        reinterpret_cast<DynFixedString*>(this)->Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1

// @f4 0x1426a8fb0
namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_2 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString::DynFixedString(const DynFixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_512_1_2

// @f4 0x1426a9010
namespace ns_bnet_impl_detail_FixedString_ctor_char_33_1_2 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_33_uint64(void* self, const char* s, size_t n);

struct FixedStringCopy {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedStringCopy(FixedStringCopy&& other);
};

FixedStringCopy::FixedStringCopy(FixedStringCopy&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_33_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_33_1_2

// @f4 0x1426a90a0
namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1_3 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_40_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_40_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_40_1_3

// @f4 0x1426a9130
namespace ns_bnet_impl_detail_FixedString_ctor_char_70 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_70_uint64(void* self, const char* s, size_t n);

struct LocalFixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    LocalFixedString(LocalFixedString&& other);
};

LocalFixedString::LocalFixedString(LocalFixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_70_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_70

// @f4 0x1426a91c0
namespace ns_bnet_impl_detail_FixedString_ctor_char_14 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_14_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_14_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_14

// @f4 0x1426aa750
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_300_1_2 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_300_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_300(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_300_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_300_1_2

// @f4 0x1426aa7c0
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_70 {
// Heap storage: a vector of characters (first, last, end of allocation).
struct CharVector {
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    CharVector* std_vector_char_bnet_impl_StdAllocator_char_operator_assign(CharVector* other);
};

// Text buffer that keeps short contents inline and moves to the heap vector when they grow.
struct InlineTextBuffer {
    CharVector heap;
    size_t length;
    char local[0x48];

    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    void bnet_impl_detail_FixedString_Append_70_uint64(const char* text, size_t count);
    InlineTextBuffer* bnet_impl_detail_FixedString_operator_assign_char_70(InlineTextBuffer* other);
};

InlineTextBuffer* InlineTextBuffer::bnet_impl_detail_FixedString_operator_assign_char_70(InlineTextBuffer* other) {
    Clear();
    if (other->heap.Capacity() != 0) {
        heap.std_vector_char_bnet_impl_StdAllocator_char_operator_assign(&other->heap);
        length = other->length;
    } else {
        bnet_impl_detail_FixedString_Append_70_uint64(other->local, other->length);
    }
    other->Clear();
    return this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_70

// @f4 0x1426ac650
namespace ns_bnet_impl_detail_FixedString_Append_16_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 15;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_16_uint64

// @f4 0x1426ac840
namespace ns_bnet_impl_detail_FixedString_Append_20_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 19;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[20];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_20_uint64

// @f4 0x1426aca30
namespace ns_bnet_impl_detail_FixedString_Append_70_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 69;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[70];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_70_uint64

// @f4 0x1426acc20
namespace ns_bnet_impl_detail_FixedString_Append_14_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 13;
    }

    void Append(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[14];
};

void FixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_14_uint64

// @f4 0x1426b0ab0
namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_14 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_14() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_14() const
{
    return current - start != 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_14

// @f4 0x1426b0bb0
namespace ns_bnet_impl_detail_FixedString_Reset_70 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_70(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_70

// @f4 0x1426b0bd0
namespace ns_bnet_impl_detail_FixedString_Reset_14 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void bnet_impl_detail_FixedString_Reset_14(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_14

// @f4 0x1426b2380
namespace ns_bnet_impl_detail_FixedString_append_20_uint64 {
void bnet_impl_detail_FixedString_Append_20_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_20_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_20_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_20_uint64

// @f4 0x1426b23a0
namespace ns_bnet_impl_detail_FixedString_append_512_1_0_uint64 {
void bnet_impl_detail_FixedString_Append_char_512_1(void* apThis);

void* bnet_impl_detail_FixedString_append_512_1_0_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_512_1(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_512_1_0_uint64

// @f4 0x1426b23c0
namespace ns_bnet_impl_detail_FixedString_append_33_uint64 {
void bnet_impl_detail_FixedString_Append_33_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_33_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_33_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_33_uint64

// @f4 0x1426b23e0
namespace ns_bnet_impl_detail_FixedString_append_65_uint64 {
void bnet_impl_detail_FixedString_Append_65_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_65_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_65_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_65_uint64

// @f4 0x1426b2400
namespace ns_bnet_impl_detail_FixedString_append_14_uint64 {
void bnet_impl_detail_FixedString_Append_14_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_14_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_14_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_14_uint64

// @f4 0x1426b2660
namespace ns_bnet_impl_detail_FixedString_c_str_14_1 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_impl_detail_FixedString_c_str_14_1(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace ns_bnet_impl_detail_FixedString_c_str_14_1

// @f4 0x1426b2670
namespace ns_bnet_impl_detail_FixedString_capacity_70_1 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr45(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x45;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_70_1

// @f4 0x1426b2690
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrD(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xd;
}

// @f4 0x1426b33f0
void bnet_impl_detail_FixedString_vFormat_10_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_10_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_10_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x1426b42d0
namespace ns_bnet_impl_detail_FixedString_reserve_char_10 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0xa.
void bnet_impl_detail_FixedString_reserve_char_10(Bytes* bytes, size_t count)
{
    if (count > 0xa) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_10

// @f4 0x1426b4b90
namespace ns_bnet_impl_detail_FixedString_vFormat_10_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_10(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_10(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_10_1

// @f4 0x1426b5790
namespace ns_bnet_impl_detail_FixedString_append_500_uint64 {
void bnet_impl_detail_FixedString_Append_500_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_500_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_500_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_500_uint64

// @f4 0x1426b6800
namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_uint64 {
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
}   // namespace ns_bnet_impl_detail_FixedString_ctor_wchar_t_128_uint64

// @f4 0x1426b6b10
namespace ns_bnet_impl_detail_FixedString_dtor_char_160 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_detail_FixedString_dtor_char_160(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_dtor_char_160

// @f4 0x1426b8ea0
namespace ns_bnet_impl_detail_FixedString_append_wchar_t_2000_1 {
void bnet_impl_detail_FixedString_Append_wchar_t_2000_1(void* apThis);

void* bnet_impl_detail_FixedString_append_wchar_t_2000_1(void* apThis)
{
	bnet_impl_detail_FixedString_Append_wchar_t_2000_1(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_wchar_t_2000_1

// @f4 0x1426b8ec0
namespace ns_bnet_impl_detail_FixedString_append_wchar_t_2000_uint64 {
void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_wchar_t_2000_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_wchar_t_2000_uint64

// @f4 0x1426b9090
namespace ns_bnet_impl_detail_FixedString_format_160_1 {
void bnet_impl_detail_FixedString_vFormat_160_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_160_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_160_1(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_160_1

// @f4 0x1426b92c0
namespace ns_bnet_impl_detail_FixedString_reserve_char_160 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct _1426b92c0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 160 bytes.
// src: reasoned name
void ReserveWithLog_1426b92c0(_1426b92c0_Buf* s, uint64_t count) {
    if (count <= 0xa0) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_160

// @f4 0x1426b9350
namespace ns_bnet_impl_detail_FixedString_resize_char_128 {
// String with a 128-byte inline buffer; switches to the heap when it outgrows it.
class SmallString_1426b9350
{
public:
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t capacity);    // makes room on the heap for capacity bytes
    void bnet_impl_detail_FixedString_resize_char_128(size_t length);

    char* data;             // 0x00
    void* pad08;
    char* localData;        // 0x10: points at buffer
    size_t length;          // 0x18
    char buffer[0x80];      // 0x20
};

// Resizes the string to length, zero-filling any growth inside the inline buffer.
void SmallString_1426b9350::bnet_impl_detail_FixedString_resize_char_128(size_t newLength)
{
    if (localData - data != 0)    // data has moved off the inline buffer
    {
        std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
    }
    else if (newLength > 0x7F)
    {
        std_vector_char_bnet_impl_StdAllocator_char_resize(newLength + 1);
        memcpy(data, buffer, length + 1);
    }
    else if (newLength > length)
    {
        memset(buffer + length, 0, newLength - length + 1);
    }
    else
    {
        buffer[newLength] = 0;
    }
    length = newLength;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_char_128

// @f4 0x1426b9600
namespace ns_bnet_impl_detail_FixedString_vFormat_160_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9600 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x9f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_160(DynFixedString_1426b9600* self, size_t needed);

int DynFixedString_1426b9600::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_160(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_160_1

// @f4 0x1426b9880
void bnet_impl_detail_FixedString_vFormat_40_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_40_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_40_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x1426b98b0
namespace ns_bnet_impl_detail_FixedString_reserve_char_40 {
extern "C" {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* fmt, const char* tag);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(void* buf, uint64_t cap);
}

struct _1426b98b0_Buf {
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;
};

// Ensures buffer capacity with threshold logging above 40 bytes.
// src: reasoned name
void ReserveWithLog_1426b98b0(_1426b98b0_Buf* s, uint64_t count) {
    if (count <= 0x28) return;
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
    }
    if ((uint64_t)(s->end - s->first) < count) {
        if (count > 0xffffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(s, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_40

// @f4 0x1426b9940
namespace ns_bnet_impl_detail_FixedString_vFormat_40_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426b9940 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x28];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x27);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_40(DynFixedString_1426b9940* self, size_t needed);

int DynFixedString_1426b9940::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_40(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_40_1

// @f4 0x1426bdd50
namespace ns_bnet_impl_detail_FixedString_assign_40 {
struct BnetStringView { const char* data; size_t size; };
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_40_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer& Assign(const BnetStringView& v); };
BnetBuffer& BnetBuffer::Assign(const BnetStringView& v) { Clear(); bnet_impl_detail_FixedString_Append_40_uint64(this, v.data, v.size); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_assign_40

// @f4 0x1426bdd90
namespace ns_bnet_impl_detail_FixedString_assign_64 {
struct BnetStringView { const char* data; size_t size; };
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_64_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer { char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
  void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
  BnetBuffer& Assign(const BnetStringView& v); };
BnetBuffer& BnetBuffer::Assign(const BnetStringView& v) { Clear(); bnet_impl_detail_FixedString_Append_64_uint64(this, v.data, v.size); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_assign_64

// @f4 0x1426be830
namespace ns_bnet_impl_detail_FixedString_ctor_char_1800_1 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineStringValue1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_1800_uint64(const char*, size_t);
    InlineStringValue1800(const InlineStringValue1800& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1800::InlineStringValue1800(const InlineStringValue1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_1800_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1800_1

// @f4 0x1426bf150
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1100 {
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_1100_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_1100(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_1100_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_1100

// @f4 0x1426bf1c0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_1800_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_detail_FixedString_operator_assign_char_1800(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_1800_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}

// @f4 0x1426bf740
namespace ns_bnet_impl_detail_FixedString_Append_1800_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1799;
    }

    void bnet_impl_detail_FixedString_Append_1800_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1800];
};

void FixedString::bnet_impl_detail_FixedString_Append_1800_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1800_uint64

// @f4 0x1426c5b90
namespace ns_bnet_impl_detail_FixedString_format_64_1 {
void bnet_impl_detail_FixedString_vFormat_64_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_64_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_64_1(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_64_1

// @f4 0x1426c5bc0
namespace ns_bnet_impl_detail_FixedString_vFormat_64_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_64(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_64(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_64_1

// @f4 0x1426cc280
namespace ns_bnet_impl_detail_FixedString_append_256_0 {
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_256_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_256_0

// @f4 0x1426cc2a0
namespace ns_bnet_impl_detail_FixedString_append_50_0 {
struct bnet_impl_detail_FixedString_append_50_0_Object;

void bnet_impl_detail_FixedString_Append_50_0(bnet_impl_detail_FixedString_append_50_0_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
bnet_impl_detail_FixedString_append_50_0_Object* bnet_impl_detail_FixedString_append_50_0(bnet_impl_detail_FixedString_append_50_0_Object* object)
{
    bnet_impl_detail_FixedString_Append_50_0(object);
    return object;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_50_0

// @f4 0x1426cc2c0
namespace ns_bnet_impl_detail_FixedString_append_80_uint64 {
void bnet_impl_detail_FixedString_Append_80_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_80_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_80_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_80_uint64

// @f4 0x1426cc2e0
namespace ns_bnet_impl_detail_FixedString_append_200_uint64 {
void bnet_impl_detail_FixedString_Append_200_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_200_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_200_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_200_uint64

// @f4 0x1426cd9b0
namespace ns_bnet_impl_detail_FixedString_ctor_6000_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_6000_0(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_6000_0(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_6000_uint64

// @f4 0x1426ceb50
namespace ns_bnet_impl_detail_FixedString_ctor_50_0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_50_0) is not in the symbol map, so the buffer size is unknown.
class LocalFixedString
{
public:
    LocalFixedString(const LocalFixedString& that);

private:
    void bnet_impl_detail_FixedString_Append_50_0(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

LocalFixedString::LocalFixedString(const LocalFixedString& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    bnet_impl_detail_FixedString_Append_50_0(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_50_0

// @f4 0x1426cf640
namespace ns_bnet_impl_detail_FixedString_Append_37_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 36;
    }

    void bnet_impl_detail_FixedString_Append_37_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[37];
};

void FixedString::bnet_impl_detail_FixedString_Append_37_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_37_uint64

// @f4 0x1426cffd0
namespace ns_bnet_impl_detail_FixedString_append_37_uint64 {
void bnet_impl_detail_FixedString_Append_37_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_37_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_37_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_37_uint64

// @f4 0x1426d0030
namespace ns_bnet_impl_detail_FixedString_capacity_37_1 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr24(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x24;
}
}   // namespace ns_bnet_impl_detail_FixedString_capacity_37_1

// @f4 0x1426d1a30
namespace ns_bnet_impl_detail_FixedString_ctor_char_40_uint64 {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_40_uint64(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_40_uint64(this);
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_40_uint64

// @f4 0x1426d2c00
void bnet_impl_detail_FixedString_Append_300_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_300_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_300_uint64(apThis);
	return apThis;
}

// @f4 0x1426d7260
namespace ns_bnet_impl_detail_FixedString_append_70_uint64 {
void bnet_impl_detail_FixedString_Append_70_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_70_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_70_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_70_uint64

// @f4 0x1426d8830
namespace ns_bnet_impl_detail_FixedString_append_16_0 {
void bnet_impl_detail_FixedString_Append_16_0(void* apThis);

void* bnet_impl_detail_FixedString_append_16_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_16_0(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_16_0

// @f4 0x1426d8850
namespace ns_bnet_impl_detail_FixedString_append_1000_0 {
void bnet_impl_detail_FixedString_Append_1000_0(void* apThis);

void* bnet_impl_detail_FixedString_append_1000_0(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1000_0(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1000_0

// @f4 0x1426d8880
namespace ns_bnet_impl_detail_FixedString_append_4096_0_2000_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_4096_0(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_4096_0(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_append_4096_0_2000_1

// @f4 0x1426d88b0
namespace ns_bnet_impl_detail_FixedString_append_char_4096_0_2000 {
struct Source {
    char pad00[8];
    void* value;      // 08
    char member[1];   // 10
};
void bnet_impl_detail_FixedString_Append_4096_0(void* result, void* member, void* value);

// Builds the result from the source's member at +0x10 and value at +8.
void* bnet_impl_detail_FixedString_append_4096_2000(void* result, Source* source)
{
    bnet_impl_detail_FixedString_Append_4096_0(result, source->member, source->value);
    return result;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_char_4096_0_2000

// @f4 0x1426d88d0
namespace ns_bnet_impl_detail_FixedString_append_4096_2048 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_4096_0(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Append(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Append(const BnetBuffer& o) { size_t n = o.size; bnet_impl_detail_FixedString_Append_4096_0(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_detail_FixedString_append_4096_2048

// @f4 0x1426d8a20
namespace ns_bnet_impl_detail_FixedString_Append_4096_0 {
extern uint64_t bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message);

struct String
{
    uint64_t unk00;
    uint64_t length;
    char buffer[0x1000];
};

static inline const uint64_t& MinValue(const uint64_t& left, const uint64_t& right)
{
    return (left < right) ? left : right;
}

void bnet_impl_detail_FixedString_Append_4096_0(String* str, const char* source, uint64_t length)
{
    if (source)
    {
        if (length == 0)
            return;

        uint64_t count = MinValue(length, 0xfff - str->length);
        memcpy(str->buffer + str->length, source, count);
        str->length += count;
        str->buffer[str->length] = 0;
        return;
    }

    if (length != 0 && bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4096_0

// @f4 0x1426d9870
void bnet_impl_detail_FixedString_vFormat_2000_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_2000_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_2000_1(apThis, apFormat, kArgs);
	return apThis;
}

// @f4 0x1426d98a0
namespace ns_bnet_impl_detail_FixedString_format_2000_0 {
void bnet_impl_detail_FixedString_vFormat_2000_0(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_2000_0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_2000_0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_2000_0

// @f4 0x1426d98d0
namespace ns_bnet_impl_detail_FixedString_format_2048_1 {
void bnet_impl_detail_FixedString_vFormat_2048_1(void* apThis, const char* apFormat, va_list aArgs);

void* bnet_impl_detail_FixedString_format_2048_1(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	bnet_impl_detail_FixedString_vFormat_2048_1(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_format_2048_1

// @f4 0x1426d9920
namespace ns_bnet_impl_detail_FixedString_reserve_char_2000 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern char str_FixedString_size_exceeded_original_capac[];
struct Bytes {
    char* first;
    char* last;
    char* end;
};
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* file, const char* message);
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(Bytes* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x7d0.
void bnet_impl_detail_FixedString_reserve_char_2000(Bytes* bytes, size_t count)
{
    if (count > 0x7d0) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(bytes, count);
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_2000

// @f4 0x1426d99c0
namespace ns_bnet_impl_detail_FixedString_reserve_char_2048 {
// A growable byte buffer with its begin, end and capacity pointers.
// src: reasoned name
struct GrowableBuffer {
    char* m_begin;  // +0x00
    char* m_end;    // +0x08
    char* m_capacity;  // +0x10
};

// FixedString warning state.  src: reasoned name
extern "C" void* bnet_Logger_s_logFct;
extern "C" int32_t bnet_Logger_s_minSeverity;
extern "C" int32_t bnet_Logger_s_maxDetail;

// Warning format and message.  src: string in the executable
extern "C" char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern "C" char str_FixedString_size_exceeded_original_capac[];

// Reports a FixedString warning.  src: reasoned name
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t kind, const char* format, const char* message);

// Reallocates the buffer for the requested byte count.  src: reasoned name
extern "C" void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(GrowableBuffer* self, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the buffer so it can hold count bytes; small requests stay inline.
// src: reasoned name
void ReserveBuffer(GrowableBuffer* self, size_t count)
{
    if (count <= 0x800)
        return;

    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);

    if ((size_t)(self->m_capacity - self->m_begin) < count) {
        if (count > (size_t)-1)
            std::_Xlength_error("vector<T> too long");
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(self, count);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_reserve_char_2048

// @f4 0x1426d9aa0
namespace ns_bnet_impl_detail_FixedString_vFormat_2000_1 {
extern int bnet_impl_StringUtil_vsnprintf(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x7d0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7cf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void bnet_impl_detail_FixedString_reserve_char_2000(DynFixedString* self, size_t needed);

int DynFixedString::FormatV(const char* fmt, va_list args) {
    int needed = bnet_impl_StringUtil_vsnprintf(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            bnet_impl_detail_FixedString_reserve_char_2000(this, neededSize + 1);
        }
        int written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_2000_1

// @f4 0x1426d9b80
namespace ns_bnet_impl_detail_FixedString_vFormat_2000_0 {
struct Range {
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
};

int bnet_impl_StringUtil_vsnprintf(void* unused, int start, void* end, void* value);

int bnet_impl_detail_FixedString_vFormat_2000_0(Range* range, void* end, void* value)
{
    int last = bnet_impl_StringUtil_vsnprintf(0, 0, end, value);
    if (last >= 0)
    {
        last = bnet_impl_StringUtil_vsnprintf(&range->unk10, 0x7d0, end, value);
        if (last >= 0 && (unsigned __int64)(__int64)last <= 0x7cf)
        {
            range->value = (__int64)last;
            return last;
        }
        range->value = 0x7cf;
        last = -1;
    }
    return last;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_2000_0

// @f4 0x1426d9c00
namespace ns_bnet_impl_detail_FixedString_vFormat_2048_1 {
int bnet_impl_StringUtil_vsnprintf(char* buffer, size_t size, const char* format, va_list arguments);

struct FormatBuffer
{
    char* begin;
    char* allocation;
    char* end;
    size_t length;
    char inlineBuffer[2048];

    size_t Capacity() const
    {
        const size_t bytes = end - begin;
        return bytes ? bytes - 1 : sizeof(inlineBuffer) - 1;
    }

    char* Data()
    {
        return (end - begin) != 0 ? begin : inlineBuffer;
    }

    void bnet_impl_detail_FixedString_reserve_char_2048(size_t bytes);
    int bnet_impl_detail_FixedString_vFormat_2048_1(const char* format, va_list arguments);
};

int FormatBuffer::bnet_impl_detail_FixedString_vFormat_2048_1(const char* format, va_list arguments)
{
    int written = bnet_impl_StringUtil_vsnprintf(0, 0, format, arguments);
    if (written >= 0)
    {
        const size_t required = written;
        if (required > Capacity())
            bnet_impl_detail_FixedString_reserve_char_2048(required + 1);

        written = bnet_impl_StringUtil_vsnprintf(Data(), Capacity() + 1, format, arguments);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity())
            length = written;
        else
        {
            length = Capacity();
            written = -1;
        }
    }
    return written;
}
}   // namespace ns_bnet_impl_detail_FixedString_vFormat_2048_1

// @f4 0x1426dc1d0
namespace ns_bnet_impl_detail_FixedString_ctor_char_1800_1_2 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void bnet_impl_detail_FixedString_Append_1800_uint64(void* self, const char* s, size_t n);

struct FixedString {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString(FixedString&& other);
};

FixedString::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        bnet_impl_detail_FixedString_Append_1800_uint64(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_1800_1_2

// @f4 0x1426dcc40
namespace ns_bnet_impl_detail_FixedString_append_1800_uint64 {
void bnet_impl_detail_FixedString_Append_1800_uint64(void* apThis);

void* bnet_impl_detail_FixedString_append_1800_uint64(void* apThis)
{
	bnet_impl_detail_FixedString_Append_1800_uint64(apThis);
	return apThis;
}
}   // namespace ns_bnet_impl_detail_FixedString_append_1800_uint64
