// Functions of bnet/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <cstring>
#include <atomic>
#include <vector>
#include <windows.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <xmmintrin.h>
#include <memory>
#include <stdarg.h>
#include <type_traits>
#include <winhttp.h>
#include <xmemory>
#include <cstdarg>
#include <stdexcept>
#include <assert.h>
#include <stddef.h>
#include <bitset>
#include "BSTArray.h"
#include <cstddef>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "shared/FixedVectorBase.h"
#include "shared/SmallBufferArray.h"
#include "shared/TextBuffer.h"

// @f4 0x1425a8fe0
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425a90e0
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor {
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425af6f0
namespace ns_bnet_impl_FixedString_4_1_1_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_4_1_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_4_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425af720
namespace ns_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425df2a0
namespace ns_bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425df2d0
namespace ns_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425df300
namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425e2780
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor {

struct FixedVectorImpl2 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2();
};

void bnet_impl_detail_FixedString_Append_char_10(void* apThis);

FixedVectorImpl2::FixedVectorImpl2()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	bnet_impl_detail_FixedString_Append_char_10(this);
}
}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425e8ca0
namespace ns_bnet_impl_FixedString_256_1_0_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_256_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425e9330
namespace ns_bnet_impl_FixedString_256_1_0_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_256_1_0_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_256_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425e9770
namespace ns_bnet_impl_FixedString_operator_assign_256_1_0 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_256_1_0(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_256_1_0(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_256_1_0

// @f4 0x1425f09e0
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

void bnet_impl_detail_FixedString_Append_char_256_0_uint64(Object* object, uint8_t* data, uint64_t value);

Object* bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor(Object* object, Object* source)
{
    object->unknown008 = 0;
    object->unknown010 = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(object, &source->unknown010, source->unknown008);
    return object;
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f0a10
namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2 {
struct bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2;
void bnet_impl_detail_FixedString_Append_char_256_0(bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2();
};

bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2::bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0(this);
}
}   // namespace ns_bnet_impl_FixedString_256_0_0_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x1425f0a40
namespace ns_bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor {
struct bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor;
void bnet_impl_detail_FixedString_Append_char_257_0(bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor();
};

bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor::bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_257_0(this);
}
}   // namespace ns_bnet_impl_FixedString_257_0_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f1d30
namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1425f9390
namespace ns_bnet_impl_FixedString_4_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_4_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f93d0
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, void*, void*);

void* bnet_impl_FixedString_256_0_1_bnet_impl_StdAllocator_char_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(apArg1, rdx, r8);
    return apArg1;
}

// @f4 0x1425f9400
// Small-buffer string: header, length, then the inline characters.
struct InlineString
{
    void* vtable;
    uint64_t length;    // 0x08
    char buffer[0x10];  // 0x10
};

void bnet_impl_detail_FixedString_Append_33_0_uint64(InlineString* string, const char* text, uint64_t length);

// Copy-constructs string from other: starts empty, then assigns other's characters.
InlineString* bnet_impl_FixedString_33_0_1_bnet_impl_StdAllocator_char_ctor(InlineString* string, const InlineString* other)
{
    string->length = 0;
    string->buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_33_0_uint64(string, other->buffer, other->length);
    return string;
}

// @f4 0x1425f9430
void bnet_impl_detail_FixedString_Append_37_0(void*, void*, void*);

void* bnet_impl_FixedString_37_0_1_bnet_impl_StdAllocator_char_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_37_0(apArg1, rdx, r8);
    return apArg1;
}

// @f4 0x1425f9460
namespace ns_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_65_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425f94a0
// Buffer of a fixed-capacity string: an allocator pointer, the current
// length and the character data. src: reasoned
struct BNetFixedBuffer {
	void* allocator;
	unsigned __int64 length;
	char data;
};

// Appends characters to a fixed-size string buffer. src: reasoned
void bnet_impl_detail_FixedString_Append_129_0_uint64(BNetFixedBuffer* target, const char* text, unsigned __int64 length);

// Clears the buffer and copies in the contents of another one. src: reasoned
BNetFixedBuffer* bnet_impl_FixedString_129_0_1_bnet_impl_StdAllocator_char_ctor(BNetFixedBuffer* target, const BNetFixedBuffer* source)
{
	target->length = 0;
	target->data = 0;
	bnet_impl_detail_FixedString_Append_129_0_uint64(target, &source->data, source->length);
	return target;
}

// @f4 0x1425f9d80
namespace ns_bnet_impl_FixedString_operator_assign_257_0 {
struct bnet_impl_FixedString_operator_assign_257_0;
void bnet_impl_detail_FixedString_Append_char_257_0(bnet_impl_FixedString_operator_assign_257_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_257_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_257_0();
};

bnet_impl_FixedString_operator_assign_257_0::bnet_impl_FixedString_operator_assign_257_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_257_0(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_257_0

// @f4 0x1425f9db0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_40_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x1425f9e20
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_40(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_40(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_2

// @f4 0x1425fc160
namespace ns_bnet_impl_FixedString_operator_assign_512_0 {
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
}   // namespace ns_bnet_impl_FixedString_operator_assign_512_0

// @f4 0x1425fe520
namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor {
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

class InlineStringValue32 : public bnet::_impl::_detail::FixedString<char,32,1,1,bnet::_impl::StdAllocator<char> > {
public:
    InlineStringValue32(const InlineStringValue32& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue32::InlineStringValue32(const InlineStringValue32& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    copyFrom(other);
}
}   // namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425fe580
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString40 {
    StringHeapStorage heap;
    size_t length;
    char local[40];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_40_uint64(const char*, size_t);
    InlineString40(const InlineString40& other);
};

// src: reasoned from inline character capacity and string append
InlineString40::InlineString40(const InlineString40& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_40_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x1425fe5e0
namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString2000 {
    StringHeapStorage heap;
    size_t length;
    char local[2000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_2000_uint64(const char*, size_t);
    InlineString2000(const InlineString2000& other);
};

// src: reasoned from inline character capacity and string append
InlineString2000::InlineString2000(const InlineString2000& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_2000_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1425ff110
namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_operator_assign {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_32_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_32_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x1425ff160
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(void*, void*, void*);

void* bnet_impl_FixedString_operator_assign_512_0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(apArg1, rdx, r8);
    return apArg1;
}

// @f4 0x1425ff190
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_3 {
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
	TextBuffer* bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_40_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_operator_assign_3

// @f4 0x1425ff1e0
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign {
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
	TextBuffer* bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_64_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x1425ff230
struct StringBuffer
{
    char* first;
    char* current;
    char* limit;
    uint64_t length;
    char buf[0x7d0];

    void Clear() { length = 0; buf[0] = 0; current = first; }
    bool IsHeap() const { return (limit - first) != 0; }
    const char* Data() const { return IsHeap() ? first : buf; }
    StringBuffer* bnet_impl_FixedString_operator_assign_2000_1(const StringBuffer& other);
    void bnet_impl_detail_FixedString_Append_2000_uint64(const char* data, uint64_t length);
};

StringBuffer* StringBuffer::bnet_impl_FixedString_operator_assign_2000_1(const StringBuffer& other)
{
    Clear();
    uint64_t len = other.length;
    bnet_impl_detail_FixedString_Append_2000_uint64(other.Data(), len);
    return this;
}

// @f4 0x142606db0
namespace ns_bnet_impl_FixedString_1800_1_0_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_1800_1_0_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_1800_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x142606e40
namespace ns_bnet_impl_FixedString_operator_assign_1800_1_0 {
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
	TextBuffer* bnet_impl_FixedString_operator_assign_1800_0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_1800_0(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_1800_0_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_1800_1_0

// @f4 0x14260a830
namespace ns_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor {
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
}   // namespace ns_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x14260a890
void bnet_impl_detail_FixedString_ctor_char_1500(void* apThis);

void* bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1500(apThis);
	return apThis;
}

// @f4 0x14260a8d0
namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x14260a910
namespace ns_bnet_impl_FixedString_150_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_150_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x14260b8c0
namespace ns_bnet_impl_FixedString_4096_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_4096_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_4096_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14260b8f0
namespace ns_bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_1500_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14260b920
namespace ns_bnet_impl_FixedString_150_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_150_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_150_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14260b950
struct RawVectorStorage
{
    void* begin;
    void* end;
    void* capacityEnd;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);

// src: reasoned name; frees a vector allocation and resets its storage pointers.
void ReleaseRawVectorAllocation(RawVectorStorage* vector)
{
    if (vector->begin) {
        bnet_impl_detail_ToValue_ctor_helper_address(vector->begin);
        vector->begin = 0;
        vector->end = 0;
        vector->capacityEnd = 0;
    }
}

// @f4 0x142611b90
namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_ctor {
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
}   // namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x142611bf0
namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString80 {
    StringHeapStorage heap;
    size_t length;
    char local[80];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_80_uint64(const char*, size_t);
    InlineString80(const InlineString80& other);
};

// src: reasoned from inline character capacity and string append
InlineString80::InlineString80(const InlineString80& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_80_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x142612020
struct BufferRange
{
    char* begin;
    char* end;
    char* capacityEnd;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);

void bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_dtor(BufferRange* range)
{
    if (range->begin)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(range->begin);
        range->begin = 0;
        range->end = 0;
        range->capacityEnd = 0;
    }
}

// @f4 0x142612050
namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14261ad70
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor_2 {


namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    uint64_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<10, 1, 1, StdAllocator<char>>::FixedString(const FixedString<10, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x14261add0
void bnet_impl_detail_FixedString_ctor_char_32(void* apThis);

void* bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_32(apThis);
	return apThis;
}

// @f4 0x14261f140
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_wchar_t {
struct Storage
{
    Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer
{
    Buffer(const char* string);

    Storage storage;
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* string);
void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(Buffer* buffer, const char* data, size_t size);

Buffer::Buffer(const char* string)
{
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(this, string, bnet_impl_StringUtil_CodePointLength_wchar_t(string) + 1);
}
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_wchar_t

// @f4 0x14261f4f0
__int64 bnet_impl_StringUtil_CodePointLength_wchar_t(const void* apString);
void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedString_operator_assign_256_wchar_t(void* apThis, const void* apString)
{
	bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_wchar_t(apString) + 1);
	return apThis;
}

// @f4 0x1426206e0
struct Buffer;

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* string);
void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(Buffer* buffer, const char* data, size_t size);

void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set(Buffer* buffer, const char* string)
{
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(buffer, string, bnet_impl_StringUtil_CodePointLength_wchar_t(string) + 1);
}

// @f4 0x142621ee0
namespace ns_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142621f10
namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142621f40
namespace ns_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x142621f70
namespace ns_bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142621fa0
namespace ns_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // free routine

struct Buffer
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
};

// Frees the buffer's memory through the free routine and clears it.
void bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char_dtor(Buffer* buffer)
{
    if (buffer->data)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
        buffer->data = 0;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace ns_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142627ba0
namespace ns_bnet_impl_FixedString_4048_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_4048_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x142627ed0
namespace ns_bnet_impl_FixedString_4048_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_4048_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_4048_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14262bc00
void bnet_impl_detail_FixedString_ctor_char_10(void* apThis);

void* bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_10(apThis);
	return apThis;
}

// @f4 0x14262fac0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_64_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x142631d00
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_32_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_32_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}

// @f4 0x1426338c0
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x1426356a0
void bnet_impl_detail_FixedString_ctor_char_128(void* apThis);

void* bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_128(apThis);
	return apThis;
}

// @f4 0x142635a90
namespace ns_bnet_impl_FixedString_operator_assign_128 {
struct SmallBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineData[1];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        end = begin;
    }

    SmallBuffer* bnet_impl_FixedString_operator_assign_128(SmallBuffer& source);
};

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBuffer* destination, SmallBuffer* source);
void bnet_impl_detail_FixedString_Append_128_uint64(SmallBuffer* destination, const char* data, size_t size);

SmallBuffer* SmallBuffer::bnet_impl_FixedString_operator_assign_128(SmallBuffer& source)
{
    Clear();
    if (source.limit - source.begin != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(this, &source);
        size = source.size;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_128_uint64(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_128

// @f4 0x142638790
namespace ns_bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426387c0
namespace ns_bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142638b30
namespace ns_bnet_impl_FixedString_operator_assign_1024_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_1024(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_1024(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_1024_1

// @f4 0x14263b570
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_10_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x14263cf80
namespace ns_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor {
// The heap block of a small-buffer string: used once the text outgrows the inline buffer.
struct HeapBlock {
    HeapBlock() : first(0), last(0), end(0) {}
    ~HeapBlock();
    void clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

// A string with a 500-byte inline buffer (the bnet memory logger's text buffer; name unknown).
class StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor {
public:
    StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor(const StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor& other);

    const char* data() const { return capacity() ? heap.first : inlineBuffer; }
    size_t capacity() const { return heap.end - heap.first; }
    void bnet_impl_detail_FixedString_Append_500_uint64(const char* text, size_t length);   // append
    void Assign(const StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor& o) { heap.clear(); size_t length = o.size; bnet_impl_detail_FixedString_Append_500_uint64(o.data(), length); }

    HeapBlock heap;
    size_t size;
    char inlineBuffer[500];
};

StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor::StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor(const StringBuffer_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor& other) : size(0)
{
    inlineBuffer[0] = 0;
    Assign(other);
}
}   // namespace ns_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x14263d340
namespace ns_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_500_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x14263e6a0
namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_operator_assign_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_10_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_10_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_operator_assign_2

// @f4 0x14263e6f0
namespace ns_bnet_impl_FixedString_operator_assign_512_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_512_1(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_char_512_1(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_512_1

// @f4 0x14263e740
namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_operator_assign {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_33_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_33_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142643970
namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class FixedString {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[2048];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue2048 : public FixedString {
public:
    InlineStringValue2048(const InlineStringValue2048& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue2048::InlineStringValue2048(const InlineStringValue2048& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x142644210
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_2048_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_operator_assign_2048_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x142644280
namespace ns_bnet_impl_FixedString_operator_assign_2048_1_2 {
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
	TextBuffer* bnet_impl_FixedString_operator_assign_2048_1_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_2048_1_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_2048_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_2048_1_2

// @f4 0x1426442d0
namespace ns_bnet_impl_FixedString_operator_assign_2048_1_3 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_2048(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_2048(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_2048_1_3

// @f4 0x142646610
namespace ns_bnet_impl_FixedString_operator_assign_256_0 {
struct bnet_impl_FixedString_operator_assign_256_0;
void bnet_impl_detail_FixedString_Append_char_256_0(bnet_impl_FixedString_operator_assign_256_0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_256_0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_256_0();
};

bnet_impl_FixedString_operator_assign_256_0::bnet_impl_FixedString_operator_assign_256_0() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_256_0(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_256_0

// @f4 0x142647f50
namespace ns_bnet_impl_FixedString_49_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_49_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x142648370
namespace ns_bnet_impl_FixedString_49_1_1_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_49_1_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_49_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142650190
void bnet_impl_detail_FixedString_ctor_char_1100(void* apThis);

void* bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1100(apThis);
	return apThis;
}

// @f4 0x142652230
namespace ns_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor_2 {
struct bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor;
void bnet_impl_detail_FixedString_Append_char_512(bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor();
};

bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor::bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_512(this);
}
}   // namespace ns_bnet_impl_FixedString_512_0_0_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x142664d20
namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_ctor {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedStringCopy
{
public:
    DynFixedStringCopy(const DynFixedStringCopy& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedStringCopy::DynFixedStringCopy(const DynFixedStringCopy& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x142665370
namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x142665670
namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_operator_assign {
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
	TextBuffer* bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_64_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_64_1_0_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142667970
void bnet_impl_detail_FixedString_ctor_char_2000(void* apThis);

void* bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_2000(apThis);
	return apThis;
}

// @f4 0x142667ed0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_2000_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_operator_assign_2000_1_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x142670310
namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_ctor {
// Copy constructor (append function bnet_impl_detail_FixedString_Append_33_uint64 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void bnet_impl_detail_FixedString_Append_33_uint64(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString::DynFixedString(const DynFixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    bnet_impl_detail_FixedString_Append_33_uint64(other.c_str(), length);
}
}   // namespace ns_bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426703b0
namespace ns_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char_ctor {
// Copy constructor (append function bnet_impl_detail_FixedString_Append_200_uint64 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void bnet_impl_detail_FixedString_Append_200_uint64(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString::DynFixedString(const DynFixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    bnet_impl_detail_FixedString_Append_200_uint64(other.c_str(), length);
}
}   // namespace ns_bnet_impl_FixedString_200_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x142672c70
namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426731a0
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void*, void*, void*);

void* bnet_impl_FixedString_operator_assign_256_0_1(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(apArg1, rdx, r8);
    return apArg1;
}

// @f4 0x1426731d0
namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_operator_assign {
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
	TextBuffer* bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_50_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142673220
namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_operator_assign {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_80_uint64(BnetBuffer* self, const char* data, size_t size);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer& Assign(const BnetBuffer& o);
};
BnetBuffer& BnetBuffer::Assign(const BnetBuffer& o) { Clear(); size_t n = o.size; bnet_impl_detail_FixedString_Append_80_uint64(this, o.Data(), n); return *this; }
}   // namespace ns_bnet_impl_FixedString_80_1_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142673270
namespace ns_bnet_impl_FixedString_operator_assign_200_1 {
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
	TextBuffer* bnet_impl_FixedString_operator_assign_200_1(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_200_1(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_200_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_200_1

// @f4 0x142674a90
namespace ns_bnet_impl_FixedString_4096_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_4096_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426751c0
namespace ns_bnet_impl_FixedString_4000_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_4000_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_4000_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142675220
namespace ns_bnet_impl_FixedString_operator_assign_4096_1 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_4096(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_4096(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_4096_1

// @f4 0x142675250
namespace ns_bnet_impl_FixedString_operator_assign_1800_1_0_2 {
struct BnetBuffer;
void bnet_impl_detail_FixedString_Append_char_1800_0(BnetBuffer* self);
struct BnetBuffer {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer& Reset();
};
BnetBuffer& BnetBuffer::Reset() { Clear(); bnet_impl_detail_FixedString_Append_char_1800_0(this); return *this; }
}   // namespace ns_bnet_impl_FixedString_operator_assign_1800_1_0_2

// @f4 0x142681790
void bnet_impl_detail_FixedString_Append_4_0(void*, void*, void*);

void* bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    bnet_impl_detail_FixedString_Append_4_0(apArg1, rdx, r8);
    return apArg1;
}

// @f4 0x1426817c0
namespace ns_bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64 {
struct bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64;
void bnet_impl_detail_FixedString_Append_4_0(bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64();
};

bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64::bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_4_0(this);
}
}   // namespace ns_bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x142681800
namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x142681840
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x142681db0
namespace ns_bnet_impl_FixedString_6000_1_0_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_6000_1_0_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_6000_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x142681f70
namespace ns_bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_operator_assign {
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
}   // namespace ns_bnet_impl_FixedString_4_0_1_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142681fc0
namespace ns_bnet_impl_FixedString_operator_assign_512_0_3 {
struct bnet_impl_FixedString_operator_assign_512_0_2;
void bnet_impl_detail_FixedString_Append_char_512(bnet_impl_FixedString_operator_assign_512_0_2* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct bnet_impl_FixedString_operator_assign_512_0_2
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	bnet_impl_FixedString_operator_assign_512_0_2();
};

bnet_impl_FixedString_operator_assign_512_0_2::bnet_impl_FixedString_operator_assign_512_0_2() :
	bFlag(false)
{
	bnet_impl_detail_FixedString_Append_char_512(this);
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_512_0_3

// @f4 0x142683f80
void bnet_impl_detail_FixedString_ctor_4000_0();

void *bnet_impl_FixedString_4000_1_0_bnet_impl_StdAllocator_char_ctor(void *object) {
  bnet_impl_detail_FixedString_ctor_4000_0();
  return object;
}

// @f4 0x142683fa0
namespace ns_bnet_impl_FixedString_4000_1_0_bnet_impl_StdAllocator_char_ctor_2 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString
{
    void Append(const char* text, size_t length);

    DynFixedString() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString(const DynFixedString& other);

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142683fa0 (stand-in name)
DynFixedString::DynFixedString(const DynFixedString& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    uint64_t length = other.count;
    const char* text = other.buffer.end - other.buffer.first != 0 ? other.buffer.first : other.buf;
    Append(text, length);
}
}   // namespace ns_bnet_impl_FixedString_4000_1_0_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x142684000
namespace ns_bnet_impl_FixedString_4000_1_0_bnet_impl_StdAllocator_char_ctor_3 {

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
}   // namespace ns_bnet_impl_FixedString_4000_1_0_bnet_impl_StdAllocator_char_ctor_3

// @f4 0x142684380
namespace ns_bnet_impl_FixedString_operator_assign_4000_1_0 {
struct Move {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Move* self, Move* other);
void bnet_impl_detail_FixedString_Append_4000_0_uint64(Move* self, void* buf, void* count);
Move* bnet_impl_FixedString_operator_assign_4000_1_0(Move* self, Move* other)
{
    self->Clear();
    if (other->p10 - other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(self, other);
        self->count = other->count;
    } else {
        bnet_impl_detail_FixedString_Append_4000_0_uint64(self, other->buf, other->count);
    }
    other->Clear();
    return self;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_4000_1_0

// @f4 0x1426843f0
namespace ns_bnet_impl_FixedString_operator_assign_4000_1_0_2 {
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
	TextBuffer* bnet_impl_FixedString_operator_assign_4000_1_0_2(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_4000_1_0_2(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_4000_0_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_4000_1_0_2

// @f4 0x1426860f0
namespace ns_bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_37_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142688590
void bnet_impl_detail_FixedString_ctor_32_0(void* apThis);

void* bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_32_0(apThis);
	return apThis;
}

// @f4 0x1426885b0
namespace ns_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_ctor_2 {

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
}   // namespace ns_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x142688c10
namespace ns_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_dtor

// @f4 0x142688f40
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_32_0_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x14268e690
namespace ns_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString300 {
    StringHeapStorage heap;
    size_t length;
    char local[300];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_300_uint64(const char*, size_t);
    InlineString300(const InlineString300& other);
};

// src: reasoned from inline character capacity and string append
InlineString300::InlineString300(const InlineString300& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_300_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x14268e6f0
namespace ns_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char_ctor {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (bnet_impl_detail_FixedString_Append_1000_0) is not in the symbol map, so the buffer size is unknown.
class LocalFixedString
{
public:
    LocalFixedString(const LocalFixedString& that);

private:
    void bnet_impl_detail_FixedString_Append_1000_0(const char* ptr, size_t len);     // Append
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
    bnet_impl_detail_FixedString_Append_1000_0(that.c_str(), that.length());
}
}   // namespace ns_bnet_impl_FixedString_1000_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x14268f990
namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_operator_assign {
// A text buffer with 16 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[16];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_16_0(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_operator_assign(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_16_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_16_1_0_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x14268f9e0
namespace ns_bnet_impl_FixedString_operator_assign_300_1 {
// A text buffer with 300 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[300];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_300_uint64(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_FixedString_operator_assign_300_1(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_300_1(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_300_uint64(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_300_1

// @f4 0x14268fa30
namespace ns_bnet_impl_FixedString_operator_assign_1000_0 {
// A text buffer with 1000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void bnet_impl_detail_FixedString_Append_1000_0(const char* a_text, unsigned long long a_length);
	TextBuffer* bnet_impl_FixedString_operator_assign_1000_0(const TextBuffer& a_other);
};

TextBuffer* TextBuffer::bnet_impl_FixedString_operator_assign_1000_0(const TextBuffer& a_other)
{
	Clear();
	bnet_impl_detail_FixedString_Append_1000_0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_1000_0

// @f4 0x1426958f0
namespace ns_bnet_impl_FixedString_16_1_1_bnet_impl_StdAllocator_char_dtor {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the owned block and clears the three pointers.
void bnet_impl_FixedString_16_1_1_bnet_impl_StdAllocator_char_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_16_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x142696610
extern "C" void bnet_impl_detail_FixedString_Append_50_uint64(void* rcx);

void bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_Set(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;

    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    bnet_impl_detail_FixedString_Append_50_uint64(rcx);
}

// @f4 0x142696630
extern "C" void bnet_impl_detail_FixedString_Append_64_uint64(void* rcx);

void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Set(void* rcx) {
    uint64_t* field_18 = (uint64_t*)((uint8_t*)rcx + 0x18);
    *field_18 = 0;

    uint8_t* field_20 = (uint8_t*)((uint8_t*)rcx + 0x20);
    *field_20 = 0;

    void* vtable = *(void**)rcx;
    void** field_8 = (void**)((uint8_t*)rcx + 0x8);
    *field_8 = vtable;

    bnet_impl_detail_FixedString_Append_64_uint64(rcx);
}

// @f4 0x14269a330
void bnet_impl_detail_FixedString_ctor_char_256(void* apThis);

void* bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_256(apThis);
	return apThis;
}

// @f4 0x14269a350
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_2 {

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
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x14269e2a0
namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x1426a8c20
namespace ns_bnet_impl_FixedString_16_1_1_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_16_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426a8c60
void bnet_impl_detail_FixedString_ctor_char_300(void* apThis);

void* bnet_impl_FixedString_300_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_300(apThis);
	return apThis;
}

// @f4 0x1426a8c80
void bnet_impl_detail_FixedString_ctor_char_20(void* apThis);

void* bnet_impl_FixedString_20_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_20(apThis);
	return apThis;
}

// @f4 0x1426a8ca0
void bnet_impl_detail_FixedString_ctor_char_512_1_0(void* apThis);

void* bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_512_1_0(apThis);
	return apThis;
}

// @f4 0x1426a8cc0
namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_2 {


namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    uint64_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<512, 1, 0, StdAllocator<char>>::FixedString(const FixedString<512, 1, 0, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_512_1_0_bnet_impl_StdAllocator_char_ctor_2

// @f4 0x1426a8d20
void bnet_impl_detail_FixedString_ctor_char_33(void* apThis);

void* bnet_impl_FixedString_33_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_33(apThis);
	return apThis;
}

// @f4 0x1426a8d40
void bnet_impl_detail_FixedString_ctor_char_40(void* apThis);

void* bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor_2(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_40(apThis);
	return apThis;
}

// @f4 0x1426a8d60
void bnet_impl_detail_FixedString_ctor_char_70(void* apThis);

void* bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_70(apThis);
	return apThis;
}

// @f4 0x1426a8d80
void bnet_impl_detail_FixedString_ctor_char_14(void* apThis);

void* bnet_impl_FixedString_14_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_14(apThis);
	return apThis;
}

// @f4 0x1426aa670
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_300_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_operator_assign_300_1_2(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x1426aa6e0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_70_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        bnet_impl_detail_FixedString_Append_70_uint64(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}

// @f4 0x1426b6760
namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_wchar_t {
struct Storage
{
    Storage() { memset(this, 0, offsetof(Storage, owned) + sizeof(owned)); current = begin; }
    ~Storage();

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    char* end;          // 0x18
    bool owned;         // 0x20
};

struct Buffer
{
    Buffer(const char* string);

    Storage storage;
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const char* string);
void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(Buffer* buffer, const char* data, size_t size);

Buffer::Buffer(const char* string)
{
    bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(this, string, bnet_impl_StringUtil_CodePointLength_wchar_t(string) + 1);
}
}   // namespace ns_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_ctor_wchar_t

// @f4 0x1426b6ae0
namespace ns_bnet_impl_FixedString_160_1_1_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_FixedString_160_1_1_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedString_160_1_1_bnet_impl_StdAllocator_char_dtor

// @f4 0x1426b6e60
__int64 bnet_impl_StringUtil_CodePointLength_wchar_t(const void* apString);
void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(void* apThis, const void* apString, __int64 aiLength);

void* bnet_impl_FixedString_operator_assign_128_wchar_t(void* apThis, const void* apString)
{
	bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(apThis, apString, bnet_impl_StringUtil_CodePointLength_wchar_t(apString) + 1);
	return apThis;
}

// @f4 0x1426b8400
uint64_t bnet_impl_StringUtil_CodePointLength_wchar_t(void* source);
uint64_t bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(void* object, void* source, uint64_t count);

uint64_t bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set(void* object, void* source)
{
    uint64_t count = bnet_impl_StringUtil_CodePointLength_wchar_t(source);
    return bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(object, source, count + 1);
}

// @f4 0x1426be7d0
namespace ns_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_ctor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) bnet_impl_detail_ToValue_ctor_helper(first); }
};

class InlineString1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void bnet_impl_detail_FixedString_Append_1800_uint64(const char*, size_t);
    InlineString1800(const InlineString1800& other);
};

// src: reasoned from inline character capacity and string append
InlineString1800::InlineString1800(const InlineString1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    bnet_impl_detail_FixedString_Append_1800_uint64(other.data(), other.size());
}
}   // namespace ns_bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426bf070
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_1100_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_operator_assign_1100_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x1426bf0e0
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void bnet_impl_detail_FixedString_Append_1800_uint64(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* bnet_impl_FixedString_operator_assign_1800_1(SmallBufferArray* a_this, SmallBufferArray* a_other)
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

// @f4 0x1426cd970
namespace ns_bnet_impl_FixedString_6000_1_0_bnet_impl_StdAllocator_char_ctor {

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
}   // namespace ns_bnet_impl_FixedString_6000_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426ceaf0
namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_ctor {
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
}   // namespace ns_bnet_impl_FixedString_50_1_0_bnet_impl_StdAllocator_char_ctor

// @f4 0x1426d19b0
namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor_uint64 {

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
}   // namespace ns_bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_ctor_uint64

// @f4 0x1426dc1b0
void bnet_impl_detail_FixedString_ctor_char_1800(void* apThis);

void* bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_1800(apThis);
	return apThis;
}
