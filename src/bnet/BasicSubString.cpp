// Functions of bnet/BasicSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <memory>
#include <stdexcept>
#include <windows.h>
#include <intrin.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <type_traits>
#include <stdlib.h>
#include <cstdarg>
#include <atomic>
#include <ctype.h>
#include <utility>
#include "shared/StringView.h"

// @f4 0x14262ed60
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void bnet_BasicSubString_char_CopyTo_bnet_JsonSubString(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	unsigned __int64 v1 = apThis->u0;
	apArg1->u0 = v1;
	apArg1->u8 = v0;
}

// @f4 0x142643940
namespace ns_bnet_BasicSubString_char_ctor {
struct Holder
{
    void* first;        // 0x00
    void* second;       // 0x08
};

void* bnet_impl_StringUtil_CodePointLength_char(void* p);

Holder* bnet_BasicSubString_char_ctor(Holder* self, void* p)
{
    self->first = p;
    self->second = bnet_impl_StringUtil_CodePointLength_char(p);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_ctor

// @f4 0x142682130
namespace ns_bnet_BasicSubString_char_operator_eq_2 {
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
int bnet_impl_StringUtil_Compare_char_uint64(const char* lhs, const char* rhs, size_t count);

struct StringView
{
    const char* data;
    size_t length;

    StringView(const char* str) : data(str), length(bnet_impl_StringUtil_CodePointLength_char(str)) {}

    size_t size() const { return length; }

    int compare(const StringView& other) const
    {
        size_t cmpLen = (std::min)(size(), other.size());
        int cmp = bnet_impl_StringUtil_Compare_char_uint64(data, other.data, cmpLen);
        if (cmp != 0) {
            return cmp;
        }
        int res = 0;
        if (length != other.length) {
            res = (length > other.length) ? 1 : -1;
        }
        return res;
    }

    bool bnet_BasicSubString_char_operator_eq_2(const char* str) const;
};

bool StringView::bnet_BasicSubString_char_operator_eq_2(const char* str) const
{
    StringView other(str);
    return length == other.length && compare(other) == 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_eq_2

// @f4 0x1426821f0
int32_t bnet_BasicSubString_char_Compare(void* a, void* b, void* c, void* d);

// True when bnet_BasicSubString_char_Compare returns a negative value.
bool bnet_BasicSubString_char_operator_lt(void* a, void* b, void* c, void* d)
{
    return bnet_BasicSubString_char_Compare(a, b, c, d) < 0;
}

// @f4 0x142682210
namespace ns_bnet_BasicSubString_char_operator_lt_2 {
extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(uint64_t);
extern "C" uint32_t bnet_impl_StringUtil_Compare_char_uint64(void*, void*, uint64_t);

struct SubString
{
    char* m0;
    uint64_t m8;
};

bool bnet_BasicSubString_char_operator_lt_2(const SubString* a1, const char* a2)
{
    uint64_t u2 = bnet_impl_StringUtil_CodePointLength_char((uint64_t)a2);
    uint64_t rdi = u2;
    uint64_t r9 = a1->m8;
    uint64_t h30 = rdi;
    uint64_t h38 = r9;
    uint64_t* r8 = (rdi < r9) ? &h30 : &h38;
    auto t1 = (void*)a2;
    int ecx = bnet_impl_StringUtil_Compare_char_uint64(a1->m0, t1, *r8);
    if (ecx == 0)
    {
        uint64_t rax = a1->m8;
        if (rax != rdi)
        {
            ecx |= -1;
            if (rax > rdi)
                ecx = 1;
        }
    }
    return ecx < 0;
}
}   // namespace ns_bnet_BasicSubString_char_operator_lt_2

// @f4 0x142682470
int bnet_impl_StringUtil_Compare_char_uint64(const void* a, const void* b, size_t count);

static const size_t& Min(const size_t& a, const size_t& b)
{
    return b < a ? b : a;
}

int bnet_BasicSubString_char_Compare(const StringView* a, const StringView* b)
{
    size_t lengthB = b->length;
    size_t lengthA = a->length;
    int result = bnet_impl_StringUtil_Compare_char_uint64(a->data, b->data, Min(lengthA, lengthB));
    if (result == 0 && a->length != b->length)
        result = a->length > b->length ? 1 : -1;
    return result;
}

// @f4 0x142682e90
struct SourceStruct
{
    char* ptr;
    uint64_t size;
};

extern "C" SourceStruct* bnet_BasicSubString_char_LTrim(SourceStruct* self)
{
    SourceStruct* pSelf = self;

    while (pSelf->size > 0)
    {
        if (pSelf->ptr[0] == 0x20)
        {
            pSelf->ptr++;
            pSelf->size--;
        }
        else
        {
            break;
        }
    }

    return pSelf;
}

// @f4 0x142683610
namespace ns_bnet_BasicSubString_char_Trim {
struct View {
    const char* text;  // 00
    size_t length;     // 08
};

// Trims the spaces from both ends of the text view.
View* bnet_BasicSubString_char_Trim(View* view)
{
    while (view->length > 0 && *view->text == ' ') {
        ++view->text;
        --view->length;
    }
    int64_t last = view->length - 1;
    while (last >= 0 && view->text[last] == ' ') {
        --last;
    }
    view->length = last + 1;
    return view;
}
}   // namespace ns_bnet_BasicSubString_char_Trim

// @f4 0x142697170
namespace ns_bnet_BasicSubString_char_str {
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
    String bnet_BasicSubString_char_str() const;
};

String View::bnet_BasicSubString_char_str() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_char_str

// @f4 0x14269f0a0
namespace ns_bnet_BasicSubString_str_32 {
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
        bnet_impl_detail_FixedString_Append_32_uint64(text, length);
    }
    void bnet_impl_detail_FixedString_Append_32_uint64(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_BasicSubString_str_32() const;
};

String View::bnet_BasicSubString_str_32() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_str_32

// @f4 0x1426b6220
extern "C" {
    void* bnet_impl_StringUtil_CodePointLength_wchar_t(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* bnet_BasicSubString_wchar_t_ctor(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = bnet_impl_StringUtil_CodePointLength_wchar_t(value);
    return self;
}

// @f4 0x1426c9a40
struct TextCursor
{
    const char* text;
    size_t length;

    TextCursor* bnet_BasicSubString_char_LTrim_lambda_0c139dae();
};

TextCursor* TextCursor::bnet_BasicSubString_char_LTrim_lambda_0c139dae()
{
    while (length > 0)
    {
        const char character = *text;
        if (!isspace(character) && character != '[' && character != ']')
            break;

        ++text;
        --length;
    }
    return this;
}

// @f4 0x1426c9aa0
namespace ns_bnet_BasicSubString_char_LTrim_lambda_5e995de1 {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice {
    const char* ptr;
    size_t len;
};

StrSlice* target(StrSlice* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim_lambda_5e995de1

// @f4 0x1426c9b00
namespace ns_bnet_BasicSubString_char_LTrim_lambda_7322c27f {
extern "C" __declspec(dllimport) int __cdecl isspace(int c);

struct StrSlice {
    const char* ptr;
    size_t len;
};

StrSlice* bnet_BasicSubString_char_LTrim_lambda_7322c27f(StrSlice* self) {
    if (self->len > 0) {
        do {
            char ch = *self->ptr;
            if (!isspace(ch) && ch != '\\' && ch != '"') {
                break;
            }
            ++self->ptr;
            --self->len;
        } while (self->len != 0);
    }
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_LTrim_lambda_7322c27f

// @f4 0x1426ca010
struct TrimmedString
{
    char* data;
    int64_t length;
};

TrimmedString* bnet_BasicSubString_char_RTrim_lambda_0c139dae(TrimmedString* str)
{
    int64_t index = str->length - 1;
    if (index >= 0)
    {
        do
        {
            char ch = str->data[index];
            if (!isspace((int)ch))
            {
                char shifted = (char)(ch - 0x5b);
                if ((shifted & 0xfd) != 0)
                    break;
            }
            --index;
        } while (index >= 0);
    }
    ++index;
    str->length = index;
    return str;
}

// @f4 0x1426ca070

StringView* bnet_BasicSubString_char_RTrim_lambda_5e995de1(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}

// @f4 0x1426ca0d0

StringView* bnet_BasicSubString_char_RTrim_lambda_7322c27f(StringView* text)
{
    int64_t index = text->length - 1;
    while (index >= 0)
    {
        char character = text->data[index];
        if (isspace(character) || character == '\\' || character == '"')
            --index;
        else
            break;
    }
    text->length = index + 1;
    return text;
}

// @f4 0x1426ca130
// A string view the trim works on.  src: reasoned name
struct TextView {
    const char* data;  // +0x00
    size_t length;     // +0x08
};

// Trims whitespace and brackets from both ends of the view.  src: reasoned name
TextView* bnet_BasicSubString_char_Trim_lambda_0c139dae(TextView* self)
{
    while (self->length > 0)
    {
        char value = self->data[0];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        ++self->data;
        --self->length;
    }

    intptr_t index = static_cast<intptr_t>(self->length) - 1;
    while (index >= 0)
    {
        char value = self->data[index];
        if (!isspace(value) && value != '[' && value != ']')
            break;

        --index;
    }

    self->length = static_cast<size_t>(index + 1);
    return self;
}

// @f4 0x1426ca1d0
namespace ns_bnet_BasicSubString_char_Trim_lambda_5e995de1 {
extern "C" void* imp_isspace;

struct Cls {
    const char* data;
    uint64_t size;
};

extern "C" Cls* bnet_BasicSubString_char_Trim_lambda_5e995de1(Cls* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_Trim_lambda_5e995de1

// @f4 0x1426ca270
namespace ns_bnet_BasicSubString_char_Trim_lambda_7322c27f {
extern "C" void* imp_isspace;

struct Cls {
    const char* data;
    uint64_t size;
};

extern "C" Cls* bnet_BasicSubString_char_Trim_lambda_7322c27f(Cls* self)
{
    while (self->size > 0) {
        char c = *self->data;
        if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
            break;
        }
        ++self->data;
        --self->size;
    }
    int64_t i = static_cast<int64_t>(self->size) - 1;
    if (i >= 0) {
        do {
            char c = self->data[i];
            if ((reinterpret_cast<int(__cdecl*)(int)>(imp_isspace))(static_cast<int>(c)) == 0 && c != '\\' && c != '"') {
                break;
            }
            --i;
        } while (i >= 0);
    }
    self->size = static_cast<uint64_t>(i + 1);
    return self;
}
}   // namespace ns_bnet_BasicSubString_char_Trim_lambda_7322c27f

// @f4 0x1426d1940
namespace ns_bnet_BasicSubString_str_40 {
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
        bnet_impl_detail_FixedString_Append_40_uint64(text, length);
    }
    void bnet_impl_detail_FixedString_Append_40_uint64(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View
{
    const char* text;
    unsigned __int64 length;
    String bnet_BasicSubString_str_40() const;
};

String View::bnet_BasicSubString_str_40() const
{
    return String(text, length);
}
}   // namespace ns_bnet_BasicSubString_str_40
