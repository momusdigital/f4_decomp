// Functions of bnet/Url in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <cstring>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include <new>
#include "shared/TextBuffer.h"

// @f4 0x14260c320
namespace ns_bnet_Url_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_Url_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_Url_dtor

// @f4 0x1426841b0
namespace ns_bnet_Url_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

struct Object
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

void bnet_impl_detail_FixedString_ctor_4000_0();

Object* bnet_Url_ctor(Object* apThis, Arg1* apArg1)
{
	bnet_impl_detail_FixedString_ctor_4000_0();
	apThis->ufc0 = (unsigned char)apArg1->ufc0;
	apThis->ufc1 = (unsigned char)apArg1->ufc1;
	return apThis;
}
}   // namespace ns_bnet_Url_ctor

// @f4 0x1426841f0
namespace ns_bnet_Url_ctor_2 {


struct DynFixedString
{
    __forceinline DynFixedString(const DynFixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        const uint64_t count = other.m_length;
        const char* text = other.m_data.first;
        if (other.m_data.end == other.m_data.first)
            text = other.m_buffer;
        Append(text, count);
    }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[0xfa0];       // +0x20
};

struct UrlRecord
{
    UrlRecord(const UrlRecord& other);

    DynFixedString m_text;
    bool m_flagA;
    bool m_flagB;
};

UrlRecord::UrlRecord(const UrlRecord& other)
    : m_text(other.m_text), m_flagA(other.m_flagA), m_flagB(other.m_flagB)
{
}

}   // namespace ns_bnet_Url_ctor_2

// @f4 0x142684270
namespace ns_bnet_Url_ctor_char {


struct Body;
void bnet_impl_detail_FixedString_Append_char_4000_0(Body* a_object);

struct Body
{
    __forceinline Body() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        bnet_impl_detail_FixedString_Append_char_4000_0(this);
    }

    TextBuffer m_data;
    uint64_t m_length;
    char m_buffer[0xFC0 - 0x20];
};

struct Object
{
    Object();

    Body m_body;
    unsigned short m_lowFC0 : 8;
    unsigned short m_highFC0 : 8;
};

Object::Object()
{
    m_lowFC0 = 0;
    m_highFC0 = 0x3B;
}

}   // namespace ns_bnet_Url_ctor_char

// @f4 0x1426842c0
namespace ns_bnet_Url_ctor_QuerySeparator {
struct DynFixedString
{
    std::vector<char> m_heap;
    size_t m_len;
    char m_buf[4000];

    DynFixedString(const char* text)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = '\0';
        m_heap.clear();
        bnet_impl_detail_FixedString_Append_char_4000_0(this, text);
    }

    static void bnet_impl_detail_FixedString_Append_char_4000_0(DynFixedString* str, const char* text);
};

struct bnet_Url_ctor_QuerySeparator
{
    DynFixedString m_str;
    uint8_t m_unkFC0;
    uint8_t m_unkFC1;

    bnet_Url_ctor_QuerySeparator(const char* text, uint8_t flag);
};

bnet_Url_ctor_QuerySeparator::bnet_Url_ctor_QuerySeparator(const char* text, uint8_t flag)
    : m_str(text)
    , m_unkFC0(0)
    , m_unkFC1(flag)
{
}
}   // namespace ns_bnet_Url_ctor_QuerySeparator

// @f4 0x142684500
namespace ns_bnet_Url_operator_assign {
// src: PDB 1.10.155
// A fixed-capacity string: short text lives in the inline buffer below, longer text in a heap vector whose
// three pointers sit at the start of the object. The class name comes from the mangled name of its Append
// method, which the shared symbol map binds at 0x142684670.
struct DynFixedString
{
    char* mData;                        // 0x000: inline buffer address, or the heap vector's begin
    char* mEnd;                         // 0x008: end of the vector / write position
    char* mCapacity;                    // 0x010: capacity pointer; equals mData while inline
    unsigned long long mLength;         // 0x018: character count
    char mInline[0xfa0];                // 0x020: storage for a short string

    void Append(const char* data, unsigned long long count);
};

namespace bnet
{
struct Url : DynFixedString
{
    bool mHeapAllocated;                // 0xfc0
    bool mOwnsBuffer;                   // 0xfc1

    Url& operator=(Url&& other);
};
}

// The heap vector's move assignment; the vector is the three pointers at the start of the object.
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(void* self, void* other);

bnet::Url& bnet::Url::operator=(Url&& other)
{
    mLength = 0;
    mInline[0] = 0;
    mEnd = mData;

    if (other.mCapacity - other.mData != 0)
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(this, &other);
        mLength = other.mLength;
    }
    else
    {
        Append(other.mInline, other.mLength);
    }

    other.mLength = 0;
    other.mInline[0] = 0;
    other.mEnd = other.mData;
    mHeapAllocated = other.mHeapAllocated;
    mOwnsBuffer = other.mOwnsBuffer;
    return *this;
}
}   // namespace ns_bnet_Url_operator_assign

// @f4 0x142684590
namespace ns_bnet_Url_operator_assign_2 {
struct FixedText
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    size_t length;
    char inlineText[4000];
    bool truncated;
    bool formatError;

    const char* Data() const
    {
        const char* heapText = heapBegin;
        return heapCapacityEnd == heapText ? inlineText : heapText;
    }
};

void bnet_impl_detail_FixedString_Append_4000_0_uint64(FixedText* text, const char* input, size_t length);

FixedText* bnet_Url_operator_assign(FixedText* destination, const FixedText& source)
{
    destination->length = 0;
    destination->inlineText[0] = '\0';
    destination->heapEnd = destination->heapBegin;

    bnet_impl_detail_FixedString_Append_4000_0_uint64(destination, source.Data(), source.length);
    destination->truncated = source.truncated;
    destination->formatError = source.formatError;
    return destination;
}
}   // namespace ns_bnet_Url_operator_assign_2

// @f4 0x1426847d0
namespace ns_bnet_Url_AppendKey {
uint64_t bnet_impl_detail_FixedString_Append_4000_0_uint64(uint64_t, uint64_t, uint32_t);
uint64_t bnet_impl_detail_FixedString_Append_char_4000_0(uint64_t, uint64_t);

extern unsigned char str_empty_8[];
extern unsigned char str_empty_23[];

uint8_t bnet_Url_AppendKey(uint64_t arg1, uint64_t arg2)
{
    uint8_t result;
    if (!(arg2 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg2);
        if (!(value211 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(arg1 + 0xfc0);
            if (!(value261 != 0)) {
                const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                *reinterpret_cast<uint8_t*>(arg1 + 0xfc0) = 1;
                if (!(value351 <= 0)) {
                    const uint64_t callResult711 = bnet_impl_detail_FixedString_Append_4000_0_uint64(arg1, reinterpret_cast<uintptr_t>(str_empty_23), 1);
                }
            } else {
                const uint64_t callResult711 = bnet_impl_detail_FixedString_Append_4000_0_uint64(arg1, arg1 + 0xfc1, 1);
            }
            bnet_impl_detail_FixedString_Append_char_4000_0(arg1, arg2);
            bnet_impl_detail_FixedString_Append_4000_0_uint64(arg1, reinterpret_cast<uintptr_t>(str_empty_8), 1);
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_bnet_Url_AppendKey

// @f4 0x142684860
namespace ns_bnet_Url_AppendPath {
// src: reasoned name. Appends one percent-encoded path segment to a URL being built in a fixed-capacity string:
// adds the '/' separator unless the URL already ends with one, then encodes the segment (callee bnet_impl_StringUtil_PercentEncode_4000_0
// escapes every character that is not URL-unreserved). Does nothing once the string has overflowed or for an
// empty segment.

// src: shared symbol map (DynFixedString: a fixed 4000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString
{
public:
    void Append(const char* str, size_t len);

    char Back() const { return GetString()[uiLength - 1]; }
    const char* GetString() const { return (pHeapCapacityEnd - pHeapBegin) != 0 ? pHeapBegin : cBuffer; }

    const char* pHeapBegin;         // +000  heap vector: first
    const char* pHeapLast;          // +008  heap vector: last
    const char* pHeapCapacityEnd;   // +010  heap vector: end of storage
    size_t uiLength;                // +018
    char cBuffer[4000];             // +020
    bool bOverflow;                 // +FC0
};

void bnet_impl_StringUtil_PercentEncode_4000_0(const char* str, DynFixedString* url);   // append str URL-encoded

void AppendUrlPathSegment(DynFixedString* url, const char* segment)
{
    if (!url->bOverflow && segment && *segment) {
        size_t length = url->uiLength;
        if (!length || url->Back() != '/') {
            url->Append("/", 1);
        }
        bnet_impl_StringUtil_PercentEncode_4000_0(segment, url);
    }
}
}   // namespace ns_bnet_Url_AppendPath

// @f4 0x1426848d0
void bnet_impl_StringUtil_PercentEncode_4000_0(void*, void*);
uint8_t bnet_Url_AppendKey();

void bnet_Url_AppendQuery(void* object, void*, void* object2)
{
    if (object2 != 0) {
        if (bnet_Url_AppendKey() != 0) {
            bnet_impl_StringUtil_PercentEncode_4000_0(object2, object);
        }
    }
}

// @f4 0x142684910
namespace ns_bnet_Url_AppendQuery_QueryArray {
// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR

extern void bnet_impl_detail_FixedString_Append_4000_0_uint64(uint64_t, int64_t, uint64_t);
extern int8_t bnet_Url_AppendKey(void);

void bnet_Url_AppendQuery_QueryArray(uint64_t url, uint64_t key, uint64_t* query) {
    if (bnet_Url_AppendKey()) {
        uint64_t length = query[3];
        uint64_t value;
        value = query[0];
        if (query[0x2] != query[0]) {
            value = query[0];
        } else {
            value = (uint64_t)((char*)query + 0x20);
        }
        bnet_impl_detail_FixedString_Append_4000_0_uint64(url, value, length);
    }
}
}   // namespace ns_bnet_Url_AppendQuery_QueryArray
