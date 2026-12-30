// Functions of bnet/JsonSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>
#include <vector>
#include <stdarg.h>
#include <stdexcept>
#include <xutility>
#include <utility>
#include <intrin.h>
#include <atomic>
#include <cstdint>
#include <stddef.h>
#include <ctype.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmemory>
#include "shared/TextSpan.h"
#include "shared/TextBuffer.h"

// @f4 0x142608120
namespace ns_bnet_JsonSubString_CopyTo_512 {
struct StringRef
{
    const char* data;
    size_t length;
};

struct FixedString
{
    uint64_t unk00;
    size_t length;
    char buffer[0x200];

    void Append(char c)
    {
        size_t available = 0x1ff - length;
        size_t copied = std::min(available, static_cast<size_t>(1));
        memcpy(buffer + length, &c, copied);
        length += copied;
        buffer[length] = 0;
    }
};

size_t bnet_impl_StringUtil_UTF16toUTF8_512(const char* text, size_t length, FixedString& out);
char bnet_JsonSubString_GetSpecialChar(char c);

void bnet_JsonSubString_CopyTo_512(const StringRef& text, FixedString& out)
{
    const char* end = text.data + text.length;
    bool escaped = false;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                const char* start = p - 1;
                size_t consumed = bnet_impl_StringUtil_UTF16toUTF8_512(start, 6, out);
                // continue after the decoded escape sequence
                p += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = bnet_JsonSubString_GetSpecialChar(*p);
        }
        else
        {
            if (*p == '\\')
            {
                escaped = true;
                continue;
            }
            c = *p;
        }
        out.Append(c);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_512

// @f4 0x14260a550
namespace ns_bnet_JsonSubString_str_512_0 {
extern void bnet_JsonSubString_CopyTo_512(void);

int64_t bnet_JsonSubString_str_512_0(uint64_t argument1,int64_t argument2)
{
  uint64_t *length = (uint64_t *)(argument2 + 8);
  *length = 0;
  int64_t result = argument2;
  *(uint8_t *)(argument2 + 0x10) = 0;
  bnet_JsonSubString_CopyTo_512();
  return result;
}
}   // namespace ns_bnet_JsonSubString_str_512_0

// @f4 0x14260e980
namespace ns_bnet_JsonSubString_GetSpecialChar {
// src: Reasoned name, decodes the character following an escape marker.
unsigned char bnet_JsonSubString_GetSpecialChar(char escapedCharacter)
{
    unsigned char decodedCharacter = ' ';
    switch (escapedCharacter)
    {
    case '"':
        decodedCharacter = '"';
        break;
    case '\\':
        decodedCharacter = '\\';
        break;
    case '/':
        decodedCharacter = '/';
        break;
    case 'n':
        decodedCharacter = '\n';
        break;
    case 'r':
        decodedCharacter = '\r';
        break;
    case 't':
        decodedCharacter = '\t';
        break;
    }
    return decodedCharacter;
}
}   // namespace ns_bnet_JsonSubString_GetSpecialChar

// @f4 0x142624c00
namespace ns_bnet_JsonSubString_CopyTo_64_1 {
struct CharRange
{
    const char* data;
    size_t      length;
};

struct OutputBuffer;

size_t bnet_impl_StringUtil_UTF16toUTF8_64_1(const char* text, uint32_t length, OutputBuffer* output); // decodes "\uXXXX", returns chars used
char   bnet_JsonSubString_GetSpecialChar(unsigned char escaped);                                      // maps an escape letter to its char
void   bnet_impl_detail_FixedString_Append_64_uint64(OutputBuffer* output, const char* text, size_t length);

inline void AppendChar(OutputBuffer* output, char character)
{
    bnet_impl_detail_FixedString_Append_64_uint64(output, &character, 1);
}

// Copies the text to the output, resolving backslash escapes.
void bnet_JsonSubString_CopyTo_64_1(const CharRange* text, OutputBuffer* output)
{
    bool escaped = false;
    const char* current = text->data;
    const char* end = current + text->length;
    for (; current != end; ++current)
    {
        char character;
        if (escaped)
        {
            if (*current == 'u')
            {
                current += bnet_impl_StringUtil_UTF16toUTF8_64_1(current - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            character = bnet_JsonSubString_GetSpecialChar(*current);
        }
        else
        {
            character = *current;
            if (character == '\\')
            {
                escaped = true;
                continue;
            }
        }
        AppendChar(output, character);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_64_1

// @f4 0x14262b5d0
namespace ns_bnet_JsonSubString_CopyTo_10_1 {
// bnet_JsonSubString_CopyTo_10_1: copies a text into an output buffer, resolving backslash escapes: "\u" escapes (six characters with
// the backslash) are decoded by bnet_impl_StringUtil_UTF16toUTF8_10_1, any other escaped character is mapped by bnet_JsonSubString_GetSpecialChar. The text
// and the buffer are private stand-ins.

struct TextSpan
{
    const char* data;
    uint64_t length;
};


uint64_t bnet_impl_StringUtil_UTF16toUTF8_10_1(const char* escape, uint64_t length, TextBuffer& output);
char bnet_JsonSubString_GetSpecialChar(char escaped);
void bnet_impl_detail_FixedString_Append_10_uint64(TextBuffer& output, const char* text, uint64_t length);

void bnet_JsonSubString_CopyTo_10_1(const TextSpan& text, TextBuffer& output)
{
    bool escaped = false;
    const char* end = text.data + text.length;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                p += bnet_impl_StringUtil_UTF16toUTF8_10_1(p - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = bnet_JsonSubString_GetSpecialChar(*p);
        }
        else if (*p == '\\')
        {
            escaped = true;
            continue;
        }
        else
        {
            c = *p;
        }
        bnet_impl_detail_FixedString_Append_10_uint64(output, &c, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_10_1

// @f4 0x14262bbb0
namespace ns_bnet_JsonSubString_str_10_1 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor
{
    bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_dtor String;

class Object
{
public:
    String bnet_JsonSubString_str_10_1() const;
    void bnet_JsonSubString_CopyTo_10_1(String& out) const;
};

String Object::bnet_JsonSubString_str_10_1() const
{
    String result;
    bnet_JsonSubString_CopyTo_10_1(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_10_1

// @f4 0x1426303a0
namespace ns_bnet_JsonSubString_Set {
struct Object
{
    void bnet_JsonSubString_Set(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::bnet_JsonSubString_Set(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace ns_bnet_JsonSubString_Set

// @f4 0x142630f30
namespace ns_bnet_JsonSubString_CopyTo_32_1 {
// A borrowed run of characters.
struct EscapedStringView {
    const char* data;
    size_t length;
};

size_t bnet_impl_StringUtil_UTF16toUTF8_32_1(const char* sequence, size_t length, void* out);
char bnet_JsonSubString_GetSpecialChar(char escape);
void bnet_impl_detail_FixedString_Append_32_uint64(void* out, const char* chars, size_t count);

// src: reasoned name (copies text into out, resolving backslash escapes; \u sequences decode as six characters)
void UnescapeString(const EscapedStringView* text, void* out)
{
    const char* cur = text->data;
    const char* end = cur + text->length;
    bool escaped = false;
    for (; cur != end; ++cur) {
        char ch;
        if (escaped) {
            if (*cur == 'u') {
                size_t consumed = bnet_impl_StringUtil_UTF16toUTF8_32_1(cur - 1, 6, out);
                cur += consumed - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(*cur);
        } else {
            if (*cur == '\\') {
                escaped = true;
                continue;
            }
            ch = *cur;
        }
        bnet_impl_detail_FixedString_Append_32_uint64(out, &ch, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_32_1

// @f4 0x142634be0
namespace ns_bnet_JsonSubString_str {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct String
{
    Buffer buffer;
    void* extra;
    char flags;
    String(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        bnet_impl_detail_FixedString_Append_128_uint64(text, length);
    }
    void bnet_impl_detail_FixedString_Append_128_uint64(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_JsonSubString_str() const;
};

String View::bnet_JsonSubString_str() const
{
    return String(text, length);
}
}   // namespace ns_bnet_JsonSubString_str

// @f4 0x142634ca0
namespace ns_bnet_JsonSubString_CopyTo_128_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_128_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_128_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_128_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_128_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_128_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_128_1

// @f4 0x142635630
namespace ns_bnet_JsonSubString_str_128_1 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor
{
    bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_dtor String;

class Object
{
public:
    String bnet_JsonSubString_str_128_1() const;
    void bnet_JsonSubString_CopyTo_128_1(String& out) const;
};

String Object::bnet_JsonSubString_str_128_1() const
{
    String result;
    bnet_JsonSubString_CopyTo_128_1(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_128_1

// @f4 0x14264fa50
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_1024_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_1024_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_1024_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_1024_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_1024_uint64(output, &value, 1);
    }
}

// @f4 0x14264fb00
namespace ns_bnet_JsonSubString_CopyTo_1100_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_1100_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_1100_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_1100_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_1100_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_1100_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_1100_1

// @f4 0x1426500f0
namespace ns_bnet_JsonSubString_str_1024_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef bnet_impl_FixedString_1024_1_1_bnet_impl_StdAllocator_char_dtor FixedString1024;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1024& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426500f0
template <>
FixedString1024 bnet::JsonSubString::str<FixedString1024>() const
{
    FixedString1024 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_1024_1

// @f4 0x142650140
namespace ns_bnet_JsonSubString_str_1100_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1100, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1100];
};
typedef bnet_impl_FixedString_1100_1_1_bnet_impl_StdAllocator_char_dtor FixedString1100;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1100& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142650140
template <>
FixedString1100 bnet::JsonSubString::str<FixedString1100>() const
{
    FixedString1100 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_1100_1

// @f4 0x14265d760
// Answers the block's secondary link.
void* bnet_JsonSubString_length(void** block)
{
    return block[1];
}

// @f4 0x14265d770
// Answers the block's secondary link.
void* bnet_JsonSubString_size(void** block)
{
    return block[1];
}

// @f4 0x1426629d0
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_40_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_40_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_40_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_40_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_40_uint64(output, &value, 1);
    }
}

// @f4 0x142662a80
namespace ns_bnet_JsonSubString_CopyTo_64_0 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_64_0(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_64_0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_64_0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_64_0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_64_0(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_64_0

// @f4 0x142667550
namespace ns_bnet_JsonSubString_CopyTo_2000_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_2000_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_2000_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_2000_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_2000_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_2000_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_2000_1

// @f4 0x142667920
namespace ns_bnet_JsonSubString_str_2000_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<2000, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[2000];
};
typedef bnet_impl_FixedString_2000_1_1_bnet_impl_StdAllocator_char_dtor FixedString2000;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_2000_1(FixedString2000& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142667920
template <>
FixedString2000 bnet::JsonSubString::str<FixedString2000>() const
{
    FixedString2000 result;
    bnet_JsonSubString_CopyTo_2000_1(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_2000_1

// @f4 0x142699720
namespace ns_bnet_JsonSubString_CopyTo_96_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_96_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_96_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_96_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_96_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_96_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_96_1

// @f4 0x1426a0e60
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_256_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_256_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_256_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_256_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_256_uint64(output, &value, 1);
    }
}

// @f4 0x1426a0f10
namespace ns_bnet_JsonSubString_CopyTo_20_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_20_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_20_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_20_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_20_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_20_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_20_1

// @f4 0x1426a0fc0
namespace ns_bnet_JsonSubString_CopyTo_512_1_0 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_char_512_1(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_512_1_0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_512_1_0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_512_1_0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_char_512_1(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_512_1_0

// @f4 0x1426a1070
namespace ns_bnet_JsonSubString_CopyTo_33_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_33_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_33_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_33_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_33_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_33_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_33_1

// @f4 0x1426a1120
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_50_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_50_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_50_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_50_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_50_uint64(output, &value, 1);
    }
}

// @f4 0x1426a11d0
namespace ns_bnet_JsonSubString_CopyTo_65_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_65_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_65_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_65_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_65_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_65_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_65_1

// @f4 0x1426a1280
namespace ns_bnet_JsonSubString_CopyTo_14_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_14_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_14_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_14_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_14_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_14_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_14_1

// @f4 0x1426a8430
namespace ns_bnet_JsonSubString_str_64_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<64, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[64];
};
typedef bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_dtor FixedString64;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString64& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426a8430
template <>
FixedString64 bnet::JsonSubString::str<FixedString64>() const
{
    FixedString64 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_64_1

// @f4 0x1426a97b0
extern "C" {
    void* bnet_impl_StringUtil_CodePointLength_char(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_JsonSubString_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = bnet_impl_StringUtil_CodePointLength_char(value);
    return self;
}

// @f4 0x1426abc10
namespace ns_bnet_JsonSubString_operator_eq {
int bnet_impl_StringUtil_Compare_char_uint64(const void* a, const void* b, size_t n);

struct Span {
    const void* data;
    size_t count;
    size_t size() const { return count; }
};

bool bnet_JsonSubString_operator_eq(const Span* a, const Span* b)
{
    if (a->size() == b->size()) {
        if (bnet_impl_StringUtil_Compare_char_uint64(a->data, b->data, std::min(a->size(), b->size())) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_bnet_JsonSubString_operator_eq

// @f4 0x1426b09c0
// src: reasoned name
struct Range {
    void* unknown000;
    uint64_t size;
};

template <class T> inline const T& Smaller(const T& left, const T& right)
{
    return right < left ? right : left;
}

// The smaller of the two sizes.
uint64_t bnet_JsonSubString_GetSmallestSize(const Range* first, const Range* second)
{
    uint64_t b = second->size; uint64_t a = first->size; return Smaller(a, b);
}


// @f4 0x1426b2650
namespace ns_bnet_JsonSubString_begin {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_JsonSubString_begin(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_JsonSubString_begin

// @f4 0x1426c5240
namespace ns_bnet_JsonSubString_str_32_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[32];
};
typedef bnet_impl_FixedString_32_1_1_bnet_impl_StdAllocator_char_dtor FixedString32;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_32_1(FixedString32& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5240
template <>
FixedString32 bnet::JsonSubString::str<FixedString32>() const
{
    FixedString32 result;
    bnet_JsonSubString_CopyTo_32_1(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_32_1

// @f4 0x1426c5290
namespace ns_bnet_JsonSubString_str_40_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<40, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[40];
};
typedef bnet_impl_FixedString_40_1_1_bnet_impl_StdAllocator_char_dtor FixedString40;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_40_1(FixedString40& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5290
template <>
FixedString40 bnet::JsonSubString::str<FixedString40>() const
{
    FixedString40 result;
    bnet_JsonSubString_CopyTo_40_1(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_40_1

// @f4 0x1426c9530
namespace ns_bnet_JsonSubString_CopyTo_256_0 {
// src: string in the executable ("Source is bigger than available space on buffer")

struct SourceText
{
    const char* text;
    uint64_t length;
};

struct OutputBuffer
{
    uint64_t unk00;
    uint64_t length;
    char data[256];
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern uint64_t bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern "C" char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

extern "C" uint64_t bnet_impl_StringUtil_UTF16toUTF8_256_0(const char* text, int count, OutputBuffer* output);
extern "C" uint8_t bnet_JsonSubString_GetSpecialChar(uint8_t ch);

void bnet_JsonSubString_CopyTo_256_0(const SourceText* source, OutputBuffer* output)
{
    const char* current = source->text;
    const char* end = source->text + source->length;
    bool escaped = false;

    for (; current != end; ++current)
    {
        uint8_t ch;

        if (escaped)
        {
            ch = *current;
            if (ch == 'u')
            {
                uint64_t consumed = bnet_impl_StringUtil_UTF16toUTF8_256_0(current - 1, 6, output);
                current -= 2;
                current += consumed;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(ch);
        }
        else
        {
            if (*current == '\\')
            {
                escaped = true;
                continue;
            }
            ch = *current;
        }

        uint64_t one = 1;

        if (output->length + 1 > 255)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LOG_SEV_ERROR, str_FixedString_Warning_s_Add_BNET_FIXED_STR,
                    "Source is bigger than available space on buffer");
        }

        uint64_t available = 255 - output->length;
        uint64_t& count = (available > 1) ? one : available;
        memcpy(output->data + output->length, &ch, count);
        output->length += count;
        output->data[output->length] = 0;
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_256_0

// @f4 0x1426c9660
namespace ns_bnet_JsonSubString_CopyTo_50_0 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_50_0(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_50_0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_50_0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_50_0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_50_0(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_50_0

// @f4 0x1426c9710
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_80_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_80_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_80_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_80_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_80_uint64(output, &value, 1);
    }
}

// @f4 0x1426c97c0
namespace ns_bnet_JsonSubString_CopyTo_200_1 {
struct TextView
{
    const char* data;
    size_t length;
};

struct TextBuffer;

char bnet_JsonSubString_GetSpecialChar(char escape);
void bnet_impl_detail_FixedString_Append_200_uint64(TextBuffer* output, const char* text, size_t length);
ptrdiff_t bnet_impl_StringUtil_UTF16toUTF8_200_1(const char* text, size_t length, TextBuffer* output);

void bnet_JsonSubString_CopyTo_200_1(const TextView& input, TextBuffer& output)
{
    const char* cursor = input.data;
    const char* end = cursor + input.length;
    bool escaping = false;
    for (; cursor != end; ++cursor)
    {
        char character;
        if (escaping)
        {
            character = *cursor;
            if (character == 'u')
            {
                cursor += bnet_impl_StringUtil_UTF16toUTF8_200_1(cursor - 1, 6, &output) - 2;
                escaping = false;
                continue;
            }
            escaping = false;
            character = bnet_JsonSubString_GetSpecialChar(character);
        }
        else
        {
            character = *cursor;
            if (character == '\\')
            {
                escaping = true;
                continue;
            }
        }
        const char appended = character;
        bnet_impl_detail_FixedString_Append_200_uint64(&output, &appended, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_200_1

// @f4 0x1426ce450
namespace ns_bnet_JsonSubString_CopyTo_37_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_37_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_37_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_37_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_37_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_37_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_37_1

// @f4 0x1426d0e70
namespace ns_bnet_JsonSubString_CopyTo_300_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_300_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_300_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_300_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_300_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_300_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_300_1

// @f4 0x1426d39b0
namespace ns_bnet_JsonSubString_CopyTo_500_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_500_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_500_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_500_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_500_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_500_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_500_1

// @f4 0x1426d6280
__int64 bnet_impl_StringUtil_CodePointLength_char(__int64);
int bnet_impl_StringUtil_Compare_char_uint64(__int64, __int64, __int64, __int64);

unsigned char bnet_JsonSubString_operator_eq_char(__int64 a0, __int64 a1)
{
    __int64 selfPtr;
    __int64 textPtr;
    __int64 textCopy;
    __int64 value;
    __int64 fieldValue;
    __int64 firstPtr;
    __int64 firstValue;
    __int64 secondValue;
    __int64 secondPtr;
    __int64 textValue;
    __int64 chosenPtr;
    __int64 firstField;
    __int64 chosenValue;
    unsigned char returnTrue;
    unsigned char returnFalse;
    selfPtr = (__int64)((__int64)(a0));
    textPtr = (__int64)((__int64)(a1));
    textCopy = (__int64)((__int64)(a1));
    value = (__int64)bnet_impl_StringUtil_CodePointLength_char((__int64)(textPtr));
    fieldValue = (__int64)(*(__int64*)((char*)(selfPtr) + 8));
    if (fieldValue == value) {
        firstPtr = (__int64)((__int64)&firstValue);
        firstValue = (__int64)(value);
        secondValue = (__int64)(fieldValue);
        secondPtr = (__int64)((__int64)&secondValue);
        textValue = (__int64)(textCopy);
        chosenPtr = (__int64)(((unsigned __int64)(value) < (unsigned __int64)(fieldValue)) ? firstPtr : secondPtr);
        firstField = (__int64)(*(__int64*)((char*)(selfPtr)));
        chosenValue = (__int64)(*(__int64*)((char*)(chosenPtr)));
        value = (int)bnet_impl_StringUtil_Compare_char_uint64((__int64)(firstField), (__int64)(textValue), (__int64)(chosenValue), (__int64)(fieldValue));
        if ((unsigned int)(value) == (unsigned int)0) {
            returnTrue = (unsigned char)((unsigned char)1);
            return (unsigned char)(returnTrue);
        }
    }
    returnFalse = (unsigned char)((unsigned char)0);
    return (unsigned char)(returnFalse);
}

// @f4 0x1426d7da0
namespace ns_bnet_JsonSubString_CopyTo_16_0 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_16_0(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_16_0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_16_0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_16_0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_16_0(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_16_0

// @f4 0x1426d7e50
namespace ns_bnet_JsonSubString_CopyTo_1000_0 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_1000_0(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_1000_0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_1000_0(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_1000_0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_1000_0(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_1000_0

// @f4 0x1426dac90
namespace ns_bnet_JsonSubString_CopyTo_70_1 {
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_70_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_70_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_70_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_70_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_70_uint64(output, &value, 1);
    }
}
}   // namespace ns_bnet_JsonSubString_CopyTo_70_1

// @f4 0x1426db0a0
namespace ns_bnet_JsonSubString_str_70_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<70, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[70];
};
typedef bnet_impl_FixedString_70_1_1_bnet_impl_StdAllocator_char_dtor FixedString70;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString70& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426db0a0
template <>
FixedString70 bnet::JsonSubString::str<FixedString70>() const
{
    FixedString70 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_70_1

// @f4 0x1426dbd40
char bnet_JsonSubString_GetSpecialChar(char value);
void bnet_impl_detail_FixedString_Append_1800_uint64(void* output, const char* bytes, unsigned int count);
size_t bnet_impl_StringUtil_UTF16toUTF8_1800_1(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_1800_1(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + bnet_impl_StringUtil_UTF16toUTF8_1800_1(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        bnet_impl_detail_FixedString_Append_1800_uint64(output, &value, 1);
    }
}

// @f4 0x1426dc160
namespace ns_bnet_JsonSubString_str_1800_1 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1800, 1, 1, StdAllocator<char>>, named after its destructor.
class bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor
{
public:
    bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor();

    TextStorage storage;
    uint64_t length;
    char local[1800];
};
typedef bnet_impl_FixedString_1800_1_1_bnet_impl_StdAllocator_char_dtor FixedString1800;

namespace bnet
{
class JsonSubString
{
public:
    void CopyTo(FixedString1800& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426dc160
template <>
FixedString1800 bnet::JsonSubString::str<FixedString1800>() const
{
    FixedString1800 result;
    CopyTo(result);
    return result;
}
}   // namespace ns_bnet_JsonSubString_str_1800_1
