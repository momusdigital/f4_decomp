// Functions of Havok/common/base/container/string/hkString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#include <ctype.h>
#include "hkPlanarPrelude.h"

// @f4 0x141654760  Havok/common/base/container/string/hkString.cpp:52
namespace ns_hkString_toUpper {
// The engine's string type.
class hkString
{
public:
    static char toLower(char c);
};

// src: PC_PDB_2019 0x141654760
char hkString::toLower(char c)
{
    if (c >= 'a' && c <= 'z')
        c -= 'a' - 'A';
    return c;
}
}   // namespace ns_hkString_toUpper

// @f4 0x141654780  Havok/common/base/container/string/hkString.cpp:58
namespace ns_hkString_toLower {
// addr: 0x141654780
// src: REASONED: ASCII upper-to-lower fold on one byte; the address is unnamed in the symbol map.

unsigned char hkString_toLower(char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 'a' - 'A';
    return c;
}
}   // namespace ns_hkString_toLower

// @f4 0x1416547a0  Havok/common/base/container/string/hkString.cpp:91
namespace ns_hkString_snprintf {
extern _locale_t cLocale;

int hkString_snprintf(char* buf, int len, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int result = _vsnprintf_l(buf, (size_t)len, fmt, cLocale, args);
    va_end(args);
    return result;
}
}   // namespace ns_hkString_snprintf

// @f4 0x1416547e0  Havok/common/base/container/string/hkString.cpp:66
namespace ns_hkString_vsnprintf {
extern void* cLocale;

int hkString_vsnprintf(char* buf, int len, const char* fmt, void* hkargs)
{
    return _vsnprintf_l(buf, len, fmt, (_locale_t)cLocale, (va_list)hkargs);
}
}   // namespace ns_hkString_vsnprintf

// @f4 0x141654810  Havok/common/base/container/string/hkString.cpp:100
extern _locale_t cLocale;

int hkString_sprintf(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsprintf_l(buffer, format, cLocale, args);
    va_end(args);
    return result;
}

// @f4 0x141654840  Havok/common/base/container/string/hkString.cpp:109
// addr: 0x141654840
// src: reasoned name

int hkString_strCmp(const char* a, const char* b)
{
    return strcmp(a, b);
}

// @f4 0x141654870  Havok/common/base/container/string/hkString.cpp:116
int hkString_strNcmp(const char* a, const char* b, uint32_t count)
{
    return strncmp(a, b, count);
}

// @f4 0x141654880  Havok/common/base/container/string/hkString.cpp:123
namespace ns_hkString_strCasecmp {
uint8_t hkString_toLower(uint8_t);

int hkString_strCasecmp(const char* a, const char* b)
{
    ptrdiff_t diff = a - b;
    for (;;) {
        uint8_t ca = (uint8_t)diff[b];
        if (ca == 0 && *b == 0)
            return 0;

        int8_t ra = hkString_toLower(ca);
        int8_t rb = hkString_toLower((uint8_t)*b);

        if (ra < rb)
            return -1;
        if (ra > rb)
            return 1;
        ++b;
    }
}
}   // namespace ns_hkString_strCasecmp

// @f4 0x141654900  Havok/common/base/container/string/hkString.cpp:144
namespace ns_hkString_strNcasecmp {
char hkString_toLower(char ch);

namespace hkString {
int strNcasecmp(const char* a, const char* b, int n);
}

// src: PC_PDB_2019 0x141654900
int hkString::strNcasecmp(const char* a, const char* b, int n)
{
    for (int i = 0; a[i] != 0 || b[i] != 0; ++i)
    {
        if (i >= n)
            break;
        char ca = hkString_toLower(a[i]);
        char cb = hkString_toLower(b[i]);
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
    }
    return 0;
}
}   // namespace ns_hkString_strNcasecmp

// @f4 0x141654990  Havok/common/base/container/string/hkString.cpp:167
void hkString_strCpy(int64_t dst,char *src)
{
  char value1;

  dst = dst - (int64_t)src;
  do {
    value1 = *src;
    src = src + 1;
    src[dst + -1] = value1;
  } while (value1 != '\0');
  return;
}

// @f4 0x1416549c0  Havok/common/base/container/string/hkString.cpp:174
namespace ns_hkString_strNcpy {
// src: PC_PDB_2019 0x1416549c0

namespace hkString
{
    // Copies up to n bytes of src into dst, skipping the call for an empty copy.
    // src: PC_PDB_2019 0x1416549c0
    void strNcpy(char* dst, char const* src, int n)
    {
        if (n)
            strncpy(dst, src, (unsigned int)n);
    }
}
}   // namespace ns_hkString_strNcpy

// @f4 0x1416549e0  Havok/common/base/container/string/hkString.cpp:184
namespace ns_hkString_strLen {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h

namespace hkString
{
    // src: PC_PDB_2019 0x1416549e0
    int strLen(const char* src);
}

// src: PC_PDB_2019 0x1416549e0 (function name)
// src: PDB 1.10.155 (parameter names)
int hkString::strLen(const char* src)
{
    return static_cast<int>(strlen(src));
}
}   // namespace ns_hkString_strLen

// @f4 0x141654a00  Havok/common/base/container/string/hkString.cpp:190
namespace ns_hkString_strCat {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h

namespace hkString
{
    // src: PC_PDB_2019 0x141654a00
    void strCat(char* dst, const char* src);
}

// src: PC_PDB_2019 0x141654a00 (function name)
// src: PDB 1.10.155 (parameter names)
void hkString::strCat(char* dst, const char* src)
{
    strcat(dst, src);
}
}   // namespace ns_hkString_strCat

// @f4 0x141654a40  Havok/common/base/container/string/hkString.cpp:197
namespace ns_hkString_strNcat {
// src: PC_PDB_2019 0x141654a40

// The string helpers the engine's own string class carries.
class hkString
{
public:
    static void strNcat(char* dst, const char* src, int count);
};

void hkString::strNcat(char* dst, const char* src, int n)
{
    if (n != 0)
        strncat(dst, src, (unsigned int)n);
}
}   // namespace ns_hkString_strNcat

// @f4 0x141654a60  Havok/common/base/container/string/hkString.cpp:207
namespace ns_hkString_atoi {
// src: PC_PDB_2019 0x141654a60
//
// Converts a string to an integer in the given base.

namespace hkString {
    int atoi(char const* in, int base);
}

int hkString::atoi(char const* in, int base)
{
    return strtoul(in, 0, base);
}
}   // namespace ns_hkString_atoi

// @f4 0x141654a80  Havok/common/base/container/string/hkString.cpp:212
namespace ns_hkString_atoll {
extern _locale_t cLocale;

int64_t hkString_atoll(const char* in, int base)
{
    return _strtoi64_l(in, 0, base, cLocale);
}
}   // namespace ns_hkString_atoll

// @f4 0x141654aa0  Havok/common/base/container/string/hkString.cpp:217
namespace ns_hkString_atoull {
// src: PC_PDB_2019 0x141654aa0
// hkString::atoull
// Converts a string to an unsigned 64-bit integer in the given base, through the
// C runtime's locale aware conversion.

extern _locale_t const cLocale;

namespace hkString
{
    unsigned __int64 atoull(char const* in, int base)
    {
        return _strtoui64_l(in, 0, base, cLocale);
    }
}
}   // namespace ns_hkString_atoull

// @f4 0x141654ac0  Havok/common/base/container/string/hkString.cpp:222
namespace ns_hkString_atof {
extern _locale_t cLocale;

float hkString_atof(const char* in)
{
    return (float)_strtod_l(in, nullptr, cLocale);
}
}   // namespace ns_hkString_atof

// @f4 0x141654af0  Havok/common/base/container/string/hkString.cpp:227
extern void (*imp_strstr)(void);

void hkString_strStr(void)
{
    imp_strstr();
    return;
}

// @f4 0x141654b00  Havok/common/base/container/string/hkString.cpp:354
namespace ns_hkString_findAllOccurrences {

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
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
        m_data[m_size] = t;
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
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

namespace hkString
{
    enum ReplaceType
    {
        REPLACE_ONE,
        REPLACE_ALL
    };

    const char* strStr(const char* haystack, const char* needle);

    // Appends the offset of each occurrence of needle in haystack (only the first for REPLACE_ONE).
    // src: PC_PDB_2019 0x141654b00
    hkBool findAllOccurrences(const char* haystack, const char* needle, hkArray<int, hkContainerHeapAllocator>& indices, ReplaceType rtype)
    {
        const size_t needleLen = ::strlen(needle);
        const char* p = strStr(haystack, needle);
        hkBool found = false;
        while (p)
        {
            found = true;
            indices.pushBack(static_cast<int>(p - haystack));
            if (rtype == REPLACE_ONE)
            {
                break;
            }
            p = strStr(p + needleLen, needle);
        }
        return found;
    }
}
}   // namespace ns_hkString_findAllOccurrences

// @f4 0x141654bf0  Havok/common/base/container/string/hkString.cpp:232
extern void (*imp_strchr)(void);

void hkString_strChr(void)
{
    imp_strchr();
    return;
}

// @f4 0x141654c00  Havok/common/base/container/string/hkString.cpp:237
namespace ns_hkString_strRchr {
extern void (*imp_strrchr)(void);

void hkString_strRchr(void)
{
    imp_strrchr();
    return;
}
}   // namespace ns_hkString_strRchr

// @f4 0x141654c10  Havok/common/base/container/string/hkString.cpp:370
bool* hkString_beginsWith(bool* result, const char* a, const char* b)
{
    const char* end = b;
    bool equal = true;

    while (*end != 0)
    {
        if (a[end - b] != *end)
        {
            equal = false;
            break;
        }
        ++end;
    }

    *result = equal;
    return result;
}

// @f4 0x141654c50  Havok/common/base/container/string/hkString.cpp:382
namespace ns_hkString_beginsWithCase {
extern int (*imp_tolower)(int);

struct CompareResult
{
    bool equal;
};

CompareResult* hkString_beginsWithCase(CompareResult* result, const char* a, const char* b)
{
    if (*b != 0)
    {
        const char* pa = a;
        const char* pb = b;
        do
        {
            int ca = imp_tolower(*pa);
            int cb = imp_tolower(*pb);
            if (ca != cb)
            {
                result->equal = false;
                return result;
            }
            ++pa;
            ++pb;
        } while (*pb != 0);
    }

    result->equal = true;
    return result;
}
}   // namespace ns_hkString_beginsWithCase

// @f4 0x141654cc0  Havok/common/base/container/string/hkString.cpp:394
namespace ns_hkString_endsWith {

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b.
    // src: PC_PDB_2019 0x141654cc0
    hkBool endsWith(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (a[offset + i] != b[i])
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace ns_hkString_endsWith

// @f4 0x141654d50  Havok/common/base/container/string/hkString.cpp:414
namespace ns_hkString_endsWithCase {

namespace hkString
{
    int strLen(const char* s);

    // Whether a ends with b, ignoring case.
    // src: PC_PDB_2019 0x141654d50
    hkBool endsWithCase(const char* a, const char* b)
    {
        int alen = strLen(a);
        int blen = strLen(b);
        if (alen < blen)
        {
            return false;
        }
        int offset = alen - blen;
        for (int i = 0; i < blen; ++i)
        {
            if (tolower(a[offset + i]) != tolower(b[i]))
            {
                return false;
            }
        }
        return true;
    }
}
}   // namespace ns_hkString_endsWithCase

// @f4 0x141654e10  Havok/common/base/container/string/hkString.cpp:434
namespace ns_hkString_lastIndexOf {
extern "C" char* hkString_strRchr(const char* str, int c);

namespace hkString {
int lastIndexOf(const char* str, char c);
}

// src: PC_PDB_2019 0x141654e10
int hkString::lastIndexOf(const char* str, char c)
{
    const char* found = hkString_strRchr(str, c);
    if (found != nullptr) return (int)(size_t)(found - str);
    return -1;
}
}   // namespace ns_hkString_lastIndexOf

// @f4 0x141654ea0  Havok/common/base/container/string/hkString.cpp:243
namespace ns_hkString_strDup_hkMemoryAllocator {
uint32_t hkString_strLen();
void* hkMemoryRouter_easyAlloc(void* array, uint32_t index);
void hkString_strCpy(void* item, void* source);

void* hkString_strDup_hkMemoryAllocator(void* src, void* alloc)
{
    uint32_t index = hkString_strLen();
    void* item = hkMemoryRouter_easyAlloc(alloc, index + 1);
    hkString_strCpy(item, src);
    return item;
}
}   // namespace ns_hkString_strDup_hkMemoryAllocator

// @f4 0x141654ef0  Havok/common/base/container/string/hkString.cpp:260
// src: PC_PDB_2019 0x141654ef0 (declaration types; members are read and written at byte offsets)

int32_t hkString_strLen(uint8_t*);
uint8_t* hkMemoryRouter_easyAlloc(uint8_t*, int32_t);
void hkString_strNcpy(uint8_t*, uint8_t*, int32_t);

uint8_t* hkString_strNdup_hkMemoryAllocator(uint8_t* src, int32_t maxlen, uint8_t* alloc)
{
    int32_t strLen;
    uint8_t* easyAlloc;
    strLen = hkString_strLen(src);
    easyAlloc = hkMemoryRouter_easyAlloc(alloc, (int32_t)((((int32_t)strLen > (int32_t)maxlen) ? (uint32_t)maxlen : (uint32_t)strLen) + 1));
    hkString_strNcpy(easyAlloc, src, (int32_t)(((int32_t)strLen > (int32_t)maxlen) ? (uint32_t)maxlen : (uint32_t)strLen));
    *(uint8_t*)(((uint8_t*)(uint8_t*)(int64_t)(int32_t)(((int32_t)strLen > (int32_t)maxlen) ? (uint32_t)maxlen : (uint32_t)strLen) + (int64_t)easyAlloc)) = (uint8_t)0x0;
    return easyAlloc;
}

// @f4 0x141654f60  Havok/common/base/container/string/hkString.cpp:251
namespace ns_hkString_strFree_hkMemoryAllocator {
void hkMemoryRouter_easyFree(void*, void*);

void hkString_strFree_hkMemoryAllocator(void* s, void* alloc)
{
    hkMemoryRouter_easyFree(alloc, s);
}
}   // namespace ns_hkString_strFree_hkMemoryAllocator

// @f4 0x141654f80  Havok/common/base/container/string/hkString.cpp:255
namespace ns_hkString_strFree {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkString_strFree_hkMemoryAllocator(uint64_t, uint64_t);

void hkString_strFree(uint64_t s)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkString_strFree_hkMemoryAllocator((uint64_t)(s), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace ns_hkString_strFree

// @f4 0x141654fb0  Havok/common/base/container/string/hkString.cpp:274
namespace ns_hkString_strDup {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkString_strDup_hkMemoryAllocator(uint64_t, uint64_t);

void hkString_strDup(uint64_t src)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkString_strDup_hkMemoryAllocator((uint64_t)(src), (uint64_t)(*(uint64_t *)(value1 + 0x58)));
  return;
}
}   // namespace ns_hkString_strDup

// @f4 0x141654fe0  Havok/common/base/container/string/hkString.cpp:279
namespace ns_hkString_strNdup {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkString_strNdup_hkMemoryAllocator(void* self, uint32_t index, void* value);

struct ThreadContext
{
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* slot;
    void* unk58;
};

void hkString_strNdup(void* src, uint32_t maxlen, void* value)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* slot = ((ThreadContext*)tls)->unk58;
    return hkString_strNdup_hkMemoryAllocator(src, maxlen, slot);
}
}   // namespace ns_hkString_strNdup

// @f4 0x141655020  Havok/common/base/container/string/hkString.cpp:286
uint8_t hkString_toLower(uint8_t character);

char* hkString_strLwr(char* text)
{
    char* original = text;
    if (*text != 0)
    {
        char* current = text;
        while (*current != 0)
        {
            *current++ = hkString_toLower((uint8_t)*current);
        }
    }
    return original;
}

// @f4 0x141655060  Havok/common/base/container/string/hkString.cpp:298
uint8_t hkString_toUpper(uint8_t character);

char* hkString_strUpr(char* text)
{
    char* original = text;
    if (*text != 0)
    {
        char* current = text;
        while (*current != 0)
        {
            *current++ = hkString_toUpper((uint8_t)*current);
        }
    }
    return original;
}

// @f4 0x1416550a0  Havok/common/base/container/string/hkString.cpp:333
namespace ns_hkString_memCpy {
void memcpy_2(void*, void*, uint64_t) throw();
void hkString_memCpy(void* dst, void* __restrict src, uint32_t n)
{
    memcpy_2(dst, src, n);
}
}   // namespace ns_hkString_memCpy

// @f4 0x1416550b0  Havok/common/base/container/string/hkString.cpp:338
namespace ns_hkString_memMove {
// src: PC_PDB_2019 0x1416550b0

namespace hkString
{
void memMove(void* dst, void const* src, int n)
{
    memmove(dst, src, (unsigned int)n);
}
}
}   // namespace ns_hkString_memMove

// @f4 0x1416550c0  Havok/common/base/container/string/hkString.cpp:343
namespace ns_hkString_memSet {
void memset_2(void*, void*, uint64_t) throw();
void hkString_memSet(void* dst, void* c, uint32_t n)
{
    memset_2(dst, c, n);
}
}   // namespace ns_hkString_memSet

// @f4 0x1416550d0  Havok/common/base/container/string/hkString.cpp:463
extern __m128 g_vectorfConstants_2_m128_f32_0;

void hkString_memClear128(uint8_t* dest, int byteCount)
{
    __m128 value = g_vectorfConstants_2_m128_f32_0;
    int count = (byteCount >> 4) - 1;
    if (count >= 0)
    {
        do
        {
            uint8_t* p = dest;
            dest += 16;
            --count;
            _mm_store_ps((float*)p, value);
        } while (count >= 0);
    }
}

// @f4 0x141655100  Havok/common/base/container/string/hkString.cpp:349
namespace ns_hkString_memCmp {
// src: PC_PDB_2019 (hkString, Havok string helpers)
class hkString {
public:
    static int memCmp(const void* buf1, const void* buf2, int n);
};

// Compares the first n bytes of two buffers like memcmp.
// src: PC_PDB_2019 0x141655100
int hkString::memCmp(const void* buf1, const void* buf2, int n)
{
    return memcmp(buf1, buf2, (unsigned int)n);
}
}   // namespace ns_hkString_memCmp

// @f4 0x142ae0940  Havok/common/base/container/string/hkString.cpp:28
namespace ns_init_cLocale {
extern const char str_C[];
extern _locale_t cLocale;

// Creates the "C" locale used for number formatting.
void init_cLocale()
{
    cLocale = _create_locale(LC_ALL, str_C);
}
}   // namespace ns_init_cLocale
