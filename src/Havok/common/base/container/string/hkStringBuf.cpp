// Functions of Havok/common/base/container/string/hkStringBuf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <atomic>
#include "shared/ValueBuffer.h"
#include "havok_base.h"

// @f4 0x14175b850  Havok/common/base/container/string/hkStringBuf.cpp:38
namespace ns_hkStringBuf_ctor_char {
struct hkStringBuf
{
    char* m_string_m_data;
    uint32_t m_string_m_size;
    uint32_t m_string_m_capacityAndFlags;
    char inlineBuffer[8];
};
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(hkStringBuf* str, int length);
void hkString_memCpy(char* dest, const void* source, int length);

hkStringBuf* hkStringBuf_ctor_char(hkStringBuf* str, const void* s)
{
    str->m_string_m_data = str->inlineBuffer;
    str->m_string_m_size = 0;
    str->m_string_m_capacityAndFlags = 0x80000080;

    if (s != 0)
    {
        int length = hkString_strLen(s);
        hkStringBuf_setLength(str, length);
        hkString_memCpy(str->m_string_m_data, s, length);
    }
    else
    {
        str->m_string_m_size = 1;
        str->inlineBuffer[0] = 0;
    }

    return str;
}
}   // namespace ns_hkStringBuf_ctor_char

// @f4 0x14175b8e0  Havok/common/base/container/string/hkStringBuf.cpp:52
namespace ns_hkStringBuf_ctor_hkStringPtr {
struct hkStringBuf {
    hkStringBuf* m_string_m_data;
    uint32_t m_string_m_size;
    uint32_t m_string_m_capacityAndFlags;
};

void hkStringBuf_operator_assign_char(hkStringBuf* self, uint64_t flags);

hkStringBuf* hkStringBuf_ctor_hkStringPtr(hkStringBuf* self, uint64_t* s)
{
    self->m_string_m_data = self + 1;
    self->m_string_m_size = 0;
    self->m_string_m_capacityAndFlags = 0x80000080;
    uint64_t flags = *s & 0xfffffffffffffffe;
    hkStringBuf_operator_assign_char(self, flags);
    return self;
}
}   // namespace ns_hkStringBuf_ctor_hkStringPtr

// @f4 0x14175b920  Havok/common/base/container/string/hkStringBuf.cpp:57
namespace ns_hkStringBuf_ctor_char_2 {
struct hkStringBuf
{
    char* m_string_m_data;
    uint32_t m_string_m_size;
    uint32_t m_string_m_capacityAndFlags;
    char buffer[0x10];
};

void hkStringBuf_appendJoin(hkStringBuf* self, void* arg2, void* arg3, void* arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7);

hkStringBuf* hkStringBuf_ctor_char_2(hkStringBuf* self, void* s0, void* s1, void* s2, uint64_t s3, uint64_t s4, uint64_t s5)
{
    char* buffer = self->buffer;
    self->m_string_m_size = 0;
    self->m_string_m_capacityAndFlags = 0x80000080;
    self->m_string_m_data = buffer;
    *buffer = 0;
    ++self->m_string_m_size;
    hkStringBuf_appendJoin(self, s0, s1, s2, s3, s4, s5);
    return self;
}
}   // namespace ns_hkStringBuf_ctor_char_2

// @f4 0x14175b980  Havok/common/base/container/string/hkStringBuf.cpp:63
namespace ns_hkStringBuf_ctor_int {
struct hkStringBuf;

struct hkStringBuf
{
    void* m_string_m_data; // +0x0
    int m_string_m_size; // +0x8
    unsigned int m_string_m_capacityAndFlags; // +0xc
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, hkStringBuf*, int, int);
void* hkString_memCpy(void*, void*, int);

hkStringBuf* hkStringBuf_ctor_int(hkStringBuf* apArg1, void* b, int apArg3)
{
    int tmp;
    apArg1->m_string_m_size = 0;
    apArg1->m_string_m_data = &apArg1->m10;
    apArg1->m_string_m_capacityAndFlags = 0x80000080;
    if ((apArg3 + 1) > 0x80)
    {
        hkArrayUtil_reserve(&tmp, hkContainerTempAllocator_s_alloc, apArg1, ((apArg3 + 1) < 0x100 ? 0x100 : apArg3 + 1), 1);
    }
    (&apArg1->m_string_m_size)[0] = apArg3 + 1;
    ((unsigned char*)apArg1->m_string_m_data)[(__int64)apArg3] = 0;
    hkString_memCpy(apArg1->m_string_m_data, b, apArg3);
    return apArg1;
}
}   // namespace ns_hkStringBuf_ctor_int

// @f4 0x14175ba20  Havok/common/base/container/string/hkStringBuf.cpp:69
namespace ns_hkStringBuf_ctor {
struct StringSource
{
    char* data;
    int length;
};

struct hkStringBuf
{
    char* m_string_m_data;
    int m_string_m_size;
    int m_string_m_capacityAndFlags;
};

struct AllocatorVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*unk18)(void* self, int* requested);
};

extern uint8_t hkContainerTempAllocator_s_alloc;

hkStringBuf* hkStringBuf_ctor(hkStringBuf* dest, StringSource* s)
{
    dest->m_string_m_data = (char*)(dest + 1);
    dest->m_string_m_size = 0;
    dest->m_string_m_capacityAndFlags = 0x80000080;

    int length = s->length;
    if (length > 0x80)
    {
        int requested = length;
        dest->m_string_m_data = (char*)(*reinterpret_cast<AllocatorVtbl**>(&hkContainerTempAllocator_s_alloc))->unk18(&hkContainerTempAllocator_s_alloc, &requested);
        dest->m_string_m_capacityAndFlags = requested;
    }

    int count = s->length;
    dest->m_string_m_size = count;
    char* src = s->data;
    char* dst = dest->m_string_m_data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace ns_hkStringBuf_ctor

// @f4 0x14175bac0  Havok/common/base/container/string/hkStringBuf.cpp:74
namespace ns_hkStringBuf_operator_assign {

// The allocator object is only known by address here.
extern char hkContainerTempAllocator_s_alloc[];

// hkString: the shared string header (pointer, size, capacity and flags).
struct hkString {
    char* m_string;
    int m_size;
    int m_capacityAndFlags;
};

struct hkStringBuf : hkString {
};

// src: PDB 1.10.155 (hkStringBuf::operator=)
hkStringBuf* hkStringBuf_operator_assign(hkStringBuf* self, const hkString* s)
{
    hkMemoryAllocator* const allocator = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
    const int capacityAndFlags = self->m_capacityAndFlags;
    if ((capacityAndFlags & 0x3fffffff) < s->m_size) {
        if (capacityAndFlags >= 0) {
            allocator->bufFree(self->m_string, capacityAndFlags & 0x3fffffff);
        }
        int newCapacity = s->m_size;
        self->m_string = (char*)allocator->bufAlloc(newCapacity);
        self->m_capacityAndFlags = newCapacity;
    }

    const int size = s->m_size;
    self->m_size = size;

    char* dst = self->m_string;
    const char* src = s->m_string;
    for (int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkStringBuf_operator_assign

// @f4 0x14175bb70  Havok/common/base/container/string/hkStringBuf.cpp:80
namespace ns_hkStringBuf_operator_assign_char {
struct HashSlot;
struct HashTable;
struct String;
uint32_t hkString_strLen(const void*);
void hkStringBuf_setLength(String*,int);
void hkString_memCpy(char*,const void*,int);
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

extern uint8_t hkContainerTempAllocator_s_alloc;

struct Object {
    uint8_t* buffer;
    uint32_t field08;
    int32_t flags;
};

Object* hkStringBuf_operator_assign_char(Object* object, void* s)
{
    if (s != 0)
    {
        uint32_t index = hkString_strLen(s);
        hkStringBuf_setLength((String*)object, index);
        hkString_memCpy((char*)object->buffer, s, index);
    }
    else
    {
        int32_t state = object->flags & 0x3fffffff;
        if (state < 1)
        {
            int32_t count = state * 2;
            uint32_t result;
            hkArrayUtil_reserve((HashSlot*)&result, (void*)&hkContainerTempAllocator_s_alloc, (HashTable*)object, count > 1 ? count : 1, 1);
        }
        (&object->field08)[0] = 1;
        *object->buffer = 0;
    }
    return object;
}
}   // namespace ns_hkStringBuf_operator_assign_char

// @f4 0x14175bc20  Havok/common/base/container/string/hkStringBuf.cpp:95
struct ByteBuffer {
    uint8_t* data;
    int32_t count;
};

int32_t hkStringBuf_indexOf(ByteBuffer* buffer, uint8_t value, int32_t start, int32_t end)
{
    int32_t last = buffer->count - 1;
    int32_t limit = end < last ? end : last;
    for (int32_t i = start; i < limit; ++i) {
        if (buffer->data[i] == value)
            return i;
    }
    return -1;
}

// @f4 0x14175bc60  Havok/common/base/container/string/hkStringBuf.cpp:108
namespace ns_hkStringBuf_indexOf_2 {
struct hkStringBuf
{
    char* m_string_m_data;
    int indexOf(int unused, int offset);
};

void* hkString_strStr(char* ptr);

int hkStringBuf::indexOf(int s, int startIndex)
{
    char* result = (char*)hkString_strStr(m_string_m_data + startIndex);
    if (result != 0)
        return (int)(result - m_string_m_data);
    return -1;
}
}   // namespace ns_hkStringBuf_indexOf_2

// @f4 0x14175bd50  Havok/common/base/container/string/hkStringBuf.cpp:146
namespace ns_hkStringBuf_lastIndexOf {


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    int lastIndexOf(char c, int start, int end) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bd50
int hkStringBuf::lastIndexOf(char c, int start, int end) const
{
    if (end > getLength())
    {
        end = getLength();
    }
    for (int i = end - 1; i >= start; --i)
    {
        if (m_string[i] == c)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkStringBuf_lastIndexOf

// @f4 0x14175bd90  Havok/common/base/container/string/hkStringBuf.cpp:161
namespace ns_hkStringBuf_lastIndexOf_2 {
namespace hkString
{
    const char* strStr(const char* haystack, const char* needle);
}

class hkStringBuf
{
public:
    int lastIndexOf(const char* needle, int startIndex, int endIndex) const;

    char* m_data;       // hkInplaceArray<char,128>::m_data
    char pad08[0x88];
};

// src: PC_PDB_2019 0x14175bd90
int hkStringBuf::lastIndexOf(const char* needle, int startIndex, int endIndex) const
{
    int result = -1;
    const char* found = hkString::strStr(m_data, needle);
    while (found)
    {
        result = (int)(found - m_data);
        found = hkString::strStr(found + 1, needle);
    }
    return result;
}
}   // namespace ns_hkStringBuf_lastIndexOf_2

// @f4 0x14175be00  Havok/common/base/container/string/hkStringBuf.cpp:175
namespace ns_hkStringBuf_compareTo {
struct hkStringBuf;

struct hkStringBuf
{
    void* m_string_m_data; // +0x0
    void compareTo();
};

void hkString_strCmp(void*);

void hkStringBuf::compareTo()
{
    hkString_strCmp(m_string_m_data);
}
}   // namespace ns_hkStringBuf_compareTo

// @f4 0x14175be10  Havok/common/base/container/string/hkStringBuf.cpp:180
namespace ns_hkStringBuf_compareToIgnoreCase {
struct hkStringBuf;

struct hkStringBuf
{
    void* m_string_m_data; // +0x0
    void compareToIgnoreCase();
};

void hkString_strCasecmp(void*);

void hkStringBuf::compareToIgnoreCase()
{
    hkString_strCasecmp(m_string_m_data);
}
}   // namespace ns_hkStringBuf_compareToIgnoreCase

// @f4 0x14175be20  Havok/common/base/container/string/hkStringBuf.cpp:185
namespace ns_hkStringBuf_operator_lt {

namespace hkString {
int strCmp(const char* a, const char* b);
}

class hkStringBuf {
public:
    const char* cString() const { return m_string; }
    hkBool operator<(const char* other) const;
    char* m_string;   // 00 (hkInplaceArray<char,128> data)
};

// src: PC_PDB_2019 0x14175be20
hkBool hkStringBuf::operator<(const char* other) const {
    return hkString::strCmp(cString(), other) < 0;
}
}   // namespace ns_hkStringBuf_operator_lt

// @f4 0x14175be50  Havok/common/base/container/string/hkStringBuf.cpp:190
int hkStringBuf_compareTo(const void* apThis, const char* apOther);

// src: PC_PDB_2019 0x14175be50
unsigned int hkStringBuf_operator_eq(const void* apThis, const char* apOther)
{
    return hkStringBuf_compareTo(apThis, apOther) == 0;
}

// @f4 0x14175be70  Havok/common/base/container/string/hkStringBuf.cpp:195
namespace ns_hkStringBuf_startsWith {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175be70
// src: PC_PDB_2019 0x14175be70
hkBool32 hkStringBuf::startsWith(const char* s) const
{
    int i = 0;
    for (; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (m_string[i] != s[i])
        {
            return false;
        }
    }
    return s[i] == 0;
}
}   // namespace ns_hkStringBuf_startsWith

// @f4 0x14175bec0  Havok/common/base/container/string/hkStringBuf.cpp:208
namespace ns_hkStringBuf_startsWithCase {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);

    inline char toLower(char c)
    {
        return static_cast<char>((c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c);
    }
}


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 startsWithCase(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bec0
hkBool32 hkStringBuf::startsWithCase(const char* s) const
{
    for (int i = 0; m_string[i] != 0 && s[i] != 0; ++i)
    {
        if (hkString::toLower(m_string[i]) != hkString::toLower(s[i]))
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkStringBuf_startsWithCase

// @f4 0x14175bf20  Havok/common/base/container/string/hkStringBuf.cpp:220
namespace ns_hkStringBuf_endsWith {
typedef unsigned int hkBool32;

namespace hkString
{
    int strLen(const char* s);
}


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    hkBool32 endsWith(const char* s) const;

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175bf20
hkBool32 hkStringBuf::endsWith(const char* s) const
{
    int len = hkString::strLen(s);
    if (len > getLength())
    {
        return false;
    }
    int offset = getLength() - len;
    for (int i = 0; i < len; ++i)
    {
        if (m_string.begin()[offset + i] != s[i])
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkStringBuf_endsWith

// @f4 0x14175bf90  Havok/common/base/container/string/hkStringBuf.cpp:239
namespace ns_hkStringBuf_endsWithCase {
struct hkStringBuf {
    char* m_string_m_data;
    int32_t m_string_m_size;
    int endsWithCase(const char* text);
};
uint32_t hkString_strLen(const void*);

static inline int lower(char c)
{
    if ((uint8_t)(c - 0x41) <= 0x19)
        return (int)(int8_t)c + 0x20;
    return (int)(int8_t)c;
}

int hkStringBuf::endsWithCase(const char* s)
{
    int start = hkString_strLen(s);
    int length = m_string_m_size;
    if (start > length - 1)
        return 0;

    int tail = length - start - 1;
    int64_t skip = (int64_t)tail;
    int64_t limit = (int64_t)start;

    for (int64_t i = 0; i < limit; ++i)
    {
        if ((char)lower(m_string_m_data[skip + i]) != (char)lower(s[i]))
            return 0;
    }
    return 1;
}
}   // namespace ns_hkStringBuf_endsWithCase

// @f4 0x14175c030  Havok/common/base/container/string/hkStringBuf.cpp:258
namespace ns_hkStringBuf_split {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// src: Havok (hkContainerTempAllocator::s_alloc)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size++] = e;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};


// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    int indexOf(char c, int startIndex = 0, int endIndex = 0x7fffffff) const;
    int split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 00
};

// src: PC_PDB_2019 0x14175c030
int hkStringBuf::split(int sep, hkArray<const char*, hkContainerTempAllocator>& bits)
{
    bits.pushBack(m_string.begin());
    int numBits = bits.getSize();
    int cur = 0;
    int i;
    while ((i = indexOf(char(sep), cur)) >= 0)
    {
        m_string[i] = 0;
        cur = i + 1;
        bits.pushBack(m_string.begin() + cur);
        numBits = bits.getSize();
    }
    return numBits;
}
}   // namespace ns_hkStringBuf_split

// @f4 0x14175c140  Havok/common/base/container/string/hkStringBuf.cpp:279
namespace ns_hkStringBuf_clear {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& operator[](int i) { return m_data[i]; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

template<typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

class hkStringBuf
{
public:
    void clear();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Leaves just the terminator.
// src: PC_PDB_2019 0x14175c140
void hkStringBuf::clear()
{
    m_string.setSize(1);
    m_string[0] = 0;
}
}   // namespace ns_hkStringBuf_clear

// @f4 0x14175c4a0  Havok/common/base/container/string/hkStringBuf.cpp:346
namespace ns_hkStringBuf_operator_add_assign {
extern uint8_t hkContainerTempAllocator_s_alloc;

uint32_t hkString_strLen(const void* key);
void hkArrayBase_char_insertAt(void* self, const void* table, uint32_t index, const void* key, uint32_t hint);

struct Context
{
    void* unk00;
    uint32_t count;
};

void* hkStringBuf_operator_add_assign(Context* self, const void* other)
{
    if (other != 0)
    {
        uint32_t hint = hkString_strLen(other);
        hkArrayBase_char_insertAt(self, &hkContainerTempAllocator_s_alloc, self->count - 1, other, hint);
    }
    return self;
}
}   // namespace ns_hkStringBuf_operator_add_assign

// @f4 0x14175c630  Havok/common/base/container/string/hkStringBuf.cpp:377
extern void hkStringBuf_clear(void);
extern void hkStringBuf_appendJoin(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t hkStringBuf_setJoin(uint64_t self,uint64_t s0,uint64_t s1,uint64_t s2, uint64_t s3,uint64_t s4,uint64_t s5)
{
  hkStringBuf_clear();
  hkStringBuf_appendJoin((uint64_t)(self), (uint64_t)(s0), (uint64_t)(s1), (uint64_t)(s2), (uint64_t)(s3), (uint64_t)(s4), (uint64_t)(s5));
  return self;
}

// @f4 0x14175c6b0  Havok/common/base/container/string/hkStringBuf.cpp:384
namespace ns_hkStringBuf_chompStart {
namespace hkMath
{
    template<typename T>
    inline T min2(T a, T b)
    {
        return (a < b) ? a : b;
    }
}

namespace hkMemUtil
{
    inline void memMove(void* dst, const void* src, int nbytes)
    {
        char* d = static_cast<char*>(dst);
        const char* s = static_cast<const char*>(src);
        if (nbytes > 0)
        {
            for (unsigned i = 0; i < unsigned(nbytes); ++i)
            {
                d[i] = s[i];
            }
        }
    }
}


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void chompStart(int n);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// Removes the first n characters (at most the whole string).
// src: PC_PDB_2019 0x14175c6b0
void hkStringBuf::chompStart(int n)
{
    n = hkMath::min2(n, getLength());
    if (n > 0)
    {
        m_string.removeAtAndCopy(0, n);
    }
}
}   // namespace ns_hkStringBuf_chompStart

// @f4 0x14175c700  Havok/common/base/container/string/hkStringBuf.cpp:393
namespace ns_hkStringBuf_chompEnd {
// src: PC_PDB_2019 0x14175c700

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this member needs is declared here.


// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    // Drops the last characters, keeping the string terminated.
    void chompEnd(int aNumChars);

private:
    void setLength(int aLength);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// Cuts the length back by the given number of characters, never below the terminator.
void hkStringBuf::chompEnd(int n)
{
    if (n > 0)
    {
        int iNewLength = m_string.getSize() - n - 1;
        setLength(iNewLength < 0 ? 0 : iNewLength);
    }
}
}   // namespace ns_hkStringBuf_chompEnd

// @f4 0x14175c730  Havok/common/base/container/string/hkStringBuf.cpp:401
namespace ns_hkStringBuf_slice {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};
namespace hkMemUtil { void memMove(void* dest, const void* src, int bytes); }
namespace hkMath { template <class T> T max2(T a, T b) { return b < a ? a : b; } }
struct hkArrayChar {
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    void setSize(int size) {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < size) {
            int newCapacity = hkMath::max2(capacity * 2, size);
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, 1);
        }
        m_size = size;
    }
    char& operator[](int index) { return m_data[index]; }
};
class hkStringBuf {
public:
    hkArrayChar m_string;
    void slice(int startOffset, int length);
};

// src: PC_PDB_2019 0x14175c730
void hkStringBuf::slice(int startOffset, int length)
{
    if (startOffset != 0)
        hkMemUtil::memMove(m_string.m_data, m_string.m_data + startOffset, length);
    m_string.setSize(length + 1);
    m_string[length] = 0;
}
}   // namespace ns_hkStringBuf_slice

// @f4 0x14175c7b0  Havok/common/base/container/string/hkStringBuf.cpp:412
namespace ns_hkStringBuf_set {
// src: PC_PDB_2019 0x14175c7b0
// hkStringBuf::set (Havok/Common/Base/Container/String/hkStringBuf.cpp): copies len characters of s (the whole string
// when len is negative) into the buffer and terminates it.

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc (src: Havok)


// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString)
namespace hkString
{
    int strLen(const char* s);
}

// src: Havok (hkMemUtil)
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

// src: Havok (hkInplaceArray<char, 128, hkContainerTempAllocator>, reduced)
class hkInplaceArrayChar128
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newCapacity, sizeof(char));
        }
        m_size = n;
    }

    char& operator[](int i) { return m_data[i]; }
    char* begin() { return m_data; }

    char* m_data;                 // 00
    int m_size;                   // 08
    int m_capacityAndFlags;       // 0c
    char m_storage[128];          // 10
};

// src: PC_PDB_2019 (hkStringBuf)
class hkStringBuf
{
public:
    void set(const char* s, int len);

    hkInplaceArrayChar128 m_string;   // 00
};

void hkStringBuf::set(const char* s, int len)
{
    if (len < 0) {
        len = hkString::strLen(s);
    }
    m_string.setSize(len + 1);
    m_string[len] = 0;
    hkMemUtil::memCpy(m_string.begin(), s, len);
}
}   // namespace ns_hkStringBuf_set

// @f4 0x14175c850  Havok/common/base/container/string/hkStringBuf.cpp:423
extern void hkStringBuf_setLength(uint64_t, uint32_t);
extern uint32_t hkString_strLen(uint64_t);
extern void hkMemUtil_memCpy(uint64_t, uint64_t, uint32_t);

void hkStringBuf_append(int64_t *self,int64_t s,int len)
{
  int value1;

  if (s != 0) {
    if (len < 0) {
      len = hkString_strLen((uint64_t)(s));
    }
    value1 = (int)self[1] + -1;
    hkStringBuf_setLength((uint64_t)(self), (uint32_t)(value1 + len));
    hkMemUtil_memCpy((uint64_t)((int64_t)value1 + *self), (uint64_t)(s), (uint32_t)(len));
  }
  return;
}

// @f4 0x14175c8e0  Havok/common/base/container/string/hkStringBuf.cpp:444
extern uint8_t hkContainerTempAllocator_s_alloc;
uint32_t hkString_strLen(const void*);
void hkArrayBase_char_insertAt(void*,const void*,uint32_t,const void*,uint32_t);

void hkStringBuf_insert(void* a, int b, void* c, int d)
{
    if (c == 0)
        return;

    int value = d;
    if (value < 0)
        value = hkString_strLen(c);

    hkArrayBase_char_insertAt(a, (const void*)&hkContainerTempAllocator_s_alloc, b, c, value);
}

// @f4 0x14175c940  Havok/common/base/container/string/hkStringBuf.cpp:456
struct Parser;
int hkStringBuf_lastIndexOf(Parser*,uint8_t,uint32_t,int);
void hkStringBuf_chompStart(Parser*,int);

void hkStringBuf_pathBasename(char* path)
{
    char* current = path;
    int backward = hkStringBuf_lastIndexOf((Parser*)current, 0x2f, 0, 0x7fffffff);
    int forward = hkStringBuf_lastIndexOf((Parser*)current, 0x5c, 0, 0x7fffffff);
    int longest = backward;
    if (forward > longest)
        longest = forward;
    if (longest >= 0)
        hkStringBuf_chompStart((Parser*)current, (uint32_t)(longest + 1));
}

// @f4 0x14175c9a0  Havok/common/base/container/string/hkStringBuf.cpp:465
struct Parser;
int hkStringBuf_lastIndexOf(Parser*,uint8_t,uint32_t,int);
void hkStringBuf_slice(void* object, int start, int count);
void hkStringBuf_clear(Parser*);

void hkStringBuf_pathDirname(void* object)
{
    int slash = hkStringBuf_lastIndexOf((Parser*)object, '/', 0, 0x7fffffff);
    int backslash = hkStringBuf_lastIndexOf((Parser*)object, '\\', 0, 0x7fffffff);
    int pos = slash;
    if (backslash > pos)
        pos = backslash;
    if (pos >= 0)
    {
        hkStringBuf_slice(object, 0, pos);
        return;
    }
    hkStringBuf_clear((Parser*)object);
}

// @f4 0x14175ccf0  Havok/common/base/container/string/hkStringBuf.cpp:524
struct Parser;

int hkStringBuf_lastIndexOf(Parser* parser, uint8_t delimiter, uint32_t flags, int maxCount);
void hkStringBuf_chompStart(Parser* parser, int value);
void hkStringBuf_clear(Parser* parser);

void hkStringBuf_pathExtension(Parser* parser)
{
    int value = hkStringBuf_lastIndexOf(parser, 0x2e, 0, 0x7fffffff);
    if (value != -1)
        hkStringBuf_chompStart(parser, value);
    else
        hkStringBuf_clear(parser);
}

// @f4 0x14175ce90  Havok/common/base/container/string/hkStringBuf.cpp:572
namespace ns_hkStringBuf_replace {
typedef unsigned int hkBool32;


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    hkBool32 replace(char from, char to, ReplaceType rt);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175ce90
hkBool32 hkStringBuf::replace(char from, char to, ReplaceType rt)
{
    hkBool32 replaced = false;
    for (int i = 0; i < getLength(); ++i)
    {
        if (m_string[i] == from)
        {
            m_string[i] = to;
            replaced = true;
            if (rt == REPLACE_ONE)
            {
                break;
            }
        }
    }
    return replaced;
}
}   // namespace ns_hkStringBuf_replace

// @f4 0x14175d180  Havok/common/base/container/string/hkStringBuf.cpp:652
struct AsciiString {
    char* data;
    int32_t length;
};

void hkStringBuf_lowerCase(AsciiString* str)
{
    for (int32_t i = 0; i < str->length - 1; ++i)
    {
        char* data = str->data;
        char c = data[i];
        data[i] = (c >= 'A' && c <= 'Z') ? c + 0x20 : c;
    }
}

// @f4 0x14175d1d0  Havok/common/base/container/string/hkStringBuf.cpp:660
namespace ns_hkStringBuf_upperCase {
namespace hkString
{
    inline char toUpper(char c)
    {
        return static_cast<char>((c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c);
    }
}


class hkStringBuf
{
public:
    int getLength() const { return m_string.getSize() - 1; }

    void upperCase();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x14175d1d0
void hkStringBuf::upperCase()
{
    for (int i = 0; i < getLength(); ++i)
    {
        m_string[i] = hkString::toUpper(m_string[i]);
    }
}
}   // namespace ns_hkStringBuf_upperCase

// @f4 0x14175d220  Havok/common/base/container/string/hkStringBuf.cpp:668
// src: PC_PDB_2019 0x14175d220  hkArray<char,hkContainerTempAllocator>& hkStringBuf::getArray()
struct hkStringBuf_getArray
{
    hkStringBuf_getArray();
};

hkStringBuf_getArray::hkStringBuf_getArray()
{
}

// @f4 0x14175d230  Havok/common/base/container/string/hkStringBuf.cpp:14
char tolower(char i)
{
    return i >= 'A' && i <= 'Z' ? i + ('a' - 'A') : i;
}

// @f4 0x14175d250  Havok/common/base/container/string/hkStringBuf.cpp:21
int toupper(char c)
{
    if ((uint8_t)(c - 'a') <= 'z' - 'a')
        return c - ('a' - 'A');
    return c;
}

// @f4 0x14175d270  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hkStringBuf(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x14175d280  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hkStringBuf(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x14175d290  Havok/common/base/container/array/hkArrayUtil.inl:43
void hkArrayUtil_constructWithArray_char(uint8_t *t,int n,int64_t tcopy)
{
  uint8_t *value1;
  int64_t value2;

  value2 = (int64_t)n;
  if (0 < n) {
    value1 = t;
    do {
      *value1 = value1[tcopy - (int64_t)t];
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}

// @f4 0x14175d2c0  Havok/common/base/container/array/hkArrayUtil.inl:24
int hkArrayUtil_constructWithCopy_char_hkStringBuf(char* dst, int n, const char* src)
{
    long long i = 0;
    while (i < n)
        dst[i++] = *src;
    return (int)i;
}

// @f4 0x14175d2f0  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_char_hkStringBuf_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };
}

void hkArrayUtil_constructWithCopy_char_hkStringBuf_2(const char** t, int n, const char* const& tcopy, hkTrait::TraitBool<true> __formal)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_char_hkStringBuf_2

// @f4 0x14175d320  Havok/common/base/container/array/hkArrayUtil.inl:61
namespace ns_hkArrayUtil_destruct_char {
namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

struct hkArrayUtil
{
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<true>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<true>)
{
}

// src: PC_PDB_2019 0x14175d320
template void hkArrayUtil::destruct<char const*>(char const** t, int n, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_destruct_char

// @f4 0x14175d330  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_char_hkContainerTempAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_char_hkContainerTempAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_char_hkContainerTempAllocator_ctor

// @f4 0x14175d350  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_char_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_char_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_char_ctor

// @f4 0x14175d370  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_char_hkContainerTempAllocator_dtor_hkStringBuf {
// src: PC_PDB_2019 0x140060630 (twin 0x14175d370)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_char_hkContainerTempAllocator_dtor_hkStringBuf

// @f4 0x14175d3e0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_char_hkContainerTempAllocator_operator_assign {
// src: placeholder name hkArray_char_hkContainerTempAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerTempAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_char_hkContainerTempAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_char_hkContainerTempAllocator_operator_assign(const hkArrayStub &a)
{
    if ((capacityAndFlags & 0x3fffffff) < a.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator &>(hkContainerTempAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = a.size;
        data = (char *)static_cast<hkMemoryAllocator &>(hkContainerTempAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = a.size;
    size = n;
    char *dst = data;
    const char *src = a.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_char_hkContainerTempAllocator_operator_assign

// @f4 0x14175d480  Havok/common/base/container/array/hkarray.inl:648
namespace ns_hkInplaceArray_char_128_hkContainerTempAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};


template <class T, int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    hkArray<T, Allocator>& operator=(const hkInplaceArray& a);

    T m_storage[N];
};

// src: PC_PDB_2019 0x14175d480

template <>
hkArray<char, hkContainerTempAllocator>& hkInplaceArray<char, 128, hkContainerTempAllocator>::operator=(const hkInplaceArray& a)
{
    if ((this->m_capacityAndFlags & hkArrayBase<char>::CAPACITY_MASK) < a.m_size)
    {
        if (this->m_capacityAndFlags >= 0)
            hkContainerTempAllocator::get().bufFree(this->m_data, this->m_capacityAndFlags & hkArrayBase<char>::CAPACITY_MASK);
        int numBytes = a.m_size;
        this->m_data = (char*)hkContainerTempAllocator::get().bufAlloc(numBytes);
        this->m_capacityAndFlags = numBytes;
    }
    int n = a.m_size;
    this->m_size = n;
    char* dst = this->m_data;
    const char* src = a.m_data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkInplaceArray_char_128_hkContainerTempAllocator_operator_assign

// @f4 0x14175d530  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_char_append_hkStringBuf {


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x14175d530
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<char>::_append(hkMemoryAllocator& alloc, const char* a, int numtoinsert);
}   // namespace ns_hkArrayBase_char_append_hkStringBuf

// @f4 0x14175d5d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_char_clearAndDeallocate_hkStringBuf {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_char_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_char_clearAndDeallocate_hkStringBuf

// @f4 0x14175d630  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_char_insertAt {
// src: PC_PDB_2019 0x14175d630
// hkArrayBase<char>::_insertAt
// Inserts count elements at the given index through the splice path.


template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<char>::_insertAt(hkMemoryAllocator& alloc, int i, char const* t, int count);
}   // namespace ns_hkArrayBase_char_insertAt

// @f4 0x14175d650  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_char_pushBack_hkStringBuf {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175d650
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<char>::_pushBack(hkMemoryAllocator& alloc, char const& t);
}   // namespace ns_hkArrayBase_char_pushBack_hkStringBuf

// @f4 0x14175d6a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_char_pushBack_hkStringBuf_2 {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175d6a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const char*>::_pushBack(hkMemoryAllocator& alloc, const char* const& t);
}   // namespace ns_hkArrayBase_char_pushBack_hkStringBuf_2

// @f4 0x14175d6f0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_char_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x14175d6f0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<char>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, char const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_char_spliceInto

// @f4 0x14175d800  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_char_hkContainerTempAllocator_clearAndDeallocate_hkStringBuf {
// src: PC_PDB_2019 0x140060630 (twin 0x14175d800)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_char_hkContainerTempAllocator_clearAndDeallocate_hkStringBuf

// @f4 0x14175d890  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_char_copyFromArray_hkStringBuf {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x14175d890
template <>
hkArrayBase<char>& hkArrayBase<char>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<char>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<char>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<char>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_char_copyFromArray_hkStringBuf

// @f4 0x14175d950  Havok/common/base/container/array/hkarray.h:355
namespace ns_hkArray_char_hkContainerTempAllocator_insertAt {
// src: PC_PDB_2019 0x14175d950
// hkArray<char, hkContainerTempAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};


// The engine's allocator instances.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* a, int numElems)
{
	_insertAt(hkContainerTempAllocator_s_alloc, i, a, numElems);
}

template void hkArray<char, hkContainerTempAllocator>::insertAt(int i, char const* t, int count);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_insertAt

// @f4 0x14175d990  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_char_hkContainerTempAllocator_pushBack_hkStringBuf {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14175d990
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<char, hkContainerTempAllocator>::pushBack(char const& e);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_pushBack_hkStringBuf

// @f4 0x14175d9e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_char_hkContainerTempAllocator_pushBack_hkStringBuf_2 {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_pushBack_hkStringBuf_2
