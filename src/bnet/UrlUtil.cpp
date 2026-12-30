// Functions of bnet/UrlUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>
#include <atomic>
#include <intrin.h>
#include <string.h>

// @f4 0x1426b5800
namespace ns_bnet_UrlUtil_ImplFindDomain_char {
struct StringView {
    const char* data;
    size_t size;
};

const char* bnet_UrlUtil_ImplFindDomainStart_char(const StringView& view);

static inline const char* FindChar(const char* first, const char* last, char ch)
{
    for (; first != last; ++first) {
        if (*first == ch) {
            break;
        }
    }
    return first;
}

static inline StringView ExtractPort(const char* begin, size_t remaining, const char* pos, const char* end)
{
    pos = FindChar(pos, end, ':');
    StringView port = { 0, 0 };
    if (pos != end) {
        port.data = pos + 1;
        port.size = remaining - (pos - begin) - 1;
    }
    return port;
}

StringView bnet_UrlUtil_ImplFindDomain_char(const StringView& input)
{
    StringView view = input;
    const char* begin = bnet_UrlUtil_ImplFindDomainStart_char(view);
    size_t remaining = input.size - (begin - input.data);
    view.data = begin;
    view.size = remaining;
    const char* end = begin + remaining;
    StringView port = ExtractPort(begin, remaining, bnet_UrlUtil_ImplFindDomainStart_char(view), end);
    StringView out;
    if (port.size != 0) {
        out.size = (port.data - begin) - 1;
    } else {
        const char* p = FindChar(begin, input.data + input.size, '/');
        out.size = p - begin;
    }
    out.data = begin;
    return out;
}
}   // namespace ns_bnet_UrlUtil_ImplFindDomain_char

// @f4 0x1426b58e0
namespace ns_bnet_UrlUtil_ImplFindDomain_wchar_t {
namespace bnet {

// A {pointer, length} view of a character range (not an owning string).
template <class T>
class BasicSubString
{
public:
    BasicSubString() : data(0), length(0) {}
    BasicSubString(const T* apFirst, const T* apLast) : data(apFirst), length(apLast - apFirst) {}
    BasicSubString(const T* apData, size_t aLength) : data(apData), length(aLength) {}
    BasicSubString(const BasicSubString& aOther) : data(aOther.data), length(aOther.length) {}

    const T* begin() const { return data; }
    const T* end() const { return data + length; }
    bool empty() const { return length == 0; }
    size_t size() const { return length; }

    const T* data;
    size_t length;
};

// The scheme separator a URL is searched for ("://"), filled in at start-up.
extern BasicSubString<wchar_t> bnet_UrlUtil_FindProtocol_data;

}

// Substring search: the first occurrence of [apSubBegin, apSubEnd) in [apBegin, apEnd), or apEnd.
const wchar_t* std_search_wchar_t_wchar_t(const wchar_t* apBegin, const wchar_t* apEnd, const wchar_t* apSubBegin, const wchar_t* apSubEnd);

// The position just past the scheme separator of aStr when a scheme is present, else the start of aStr.
// Q14: the ellipsis keeps this helper out of line (as the game keeps it) while its body stays visible to the caller.
const wchar_t* bnet_UrlUtil_ImplFindDomainStart_wchar_t(bnet::BasicSubString<wchar_t> aStr, ...)
{
    const wchar_t* pFind = std_search_wchar_t_wchar_t(aStr.begin(), aStr.end(), bnet::bnet_UrlUtil_FindProtocol_data.begin(), bnet::bnet_UrlUtil_FindProtocol_data.end());
    if (pFind == aStr.end() || pFind == aStr.begin())
        return aStr.begin();
    return pFind + bnet::bnet_UrlUtil_FindProtocol_data.size();
}

namespace bnet {
namespace UrlUtil {
namespace {

// The first occurrence of aChar in [apFirst, apLast), or apLast.
template <class T>
const T* ImplFind(const T* apFirst, const T* apLast, T aChar)
{
    while (apFirst != apLast && *apFirst != aChar)
        ++apFirst;
    return apFirst;
}

// The host part of aUrl: from the start of the domain up to a port separator that is followed by
// a port, else up to the first path separator, else to the end of aUrl.
BasicSubString<wchar_t> ImplFindDomain(BasicSubString<wchar_t> aUrl)
{
    const wchar_t* pStart = bnet_UrlUtil_ImplFindDomainStart_wchar_t(aUrl);
    BasicSubString<wchar_t> domain(pStart, aUrl.end());
    const wchar_t* pColon = ImplFind(bnet_UrlUtil_ImplFindDomainStart_wchar_t(domain), domain.end(), L':');
    if (pColon != domain.end())
    {
        BasicSubString<wchar_t> port(pColon + 1, domain.end() - (pColon + 1));
        if (!port.empty())
            return BasicSubString<wchar_t>(pStart, (port.begin() - 1) - pStart);
    }
    const wchar_t* pUrlEnd = aUrl.end();
    return BasicSubString<wchar_t>(pStart, ImplFind(pStart, pUrlEnd, L'/'));
}

}
}
}
}   // namespace ns_bnet_UrlUtil_ImplFindDomain_wchar_t

// @f4 0x1426b59e0
namespace ns_bnet_UrlUtil_ImplFindDomainStart_char {
// Searches a text span for the global marker (bnet_UrlUtil_FindProtocol_data, bnet_UrlUtil_FindProtocol_data_2 two-byte units) and returns the position
// just past the marker; when the marker is missing or at the very start, returns the start. Real name unknown.

extern const uint16_t* bnet_UrlUtil_FindProtocol_data;   // marker text
extern size_t bnet_UrlUtil_FindProtocol_data_2;            // marker length

const char* std_search_char_wchar_t(const char* first, const char* last, const uint16_t* patternFirst, const uint16_t* patternLast);

struct TextSpan
{
    const char* data;
    size_t length;
};

const char* bnet_UrlUtil_ImplFindDomainStart_char(const TextSpan& text)
{
    const char* first = text.data;
    const char* last = first + text.length;
    const uint16_t* marker = bnet_UrlUtil_FindProtocol_data;
    size_t markerLength = bnet_UrlUtil_FindProtocol_data_2;
    const char* found = std_search_char_wchar_t(first, last, marker, marker + markerLength);
    if (found != last) {
        size_t offset = found - first;
        if (offset != 0)
            return first + offset + markerLength;
    }
    return first;
}
}   // namespace ns_bnet_UrlUtil_ImplFindDomainStart_char

// @f4 0x1426b5a50
uint64_t std_search_wchar_t_wchar_t(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t bnet_UrlUtil_FindProtocol_data;
extern uint64_t bnet_UrlUtil_FindProtocol_data_2;

uint64_t bnet_UrlUtil_ImplFindDomainStart_wchar_t(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = bnet_UrlUtil_FindProtocol_data;
    const uint64_t value4 = bnet_UrlUtil_FindProtocol_data_2;
    const uint64_t callResult1 = std_search_wchar_t_wchar_t(value1, value1 + (value2 * 2), value3, value3 + (value4 * 2));
    if (!(callResult1 == value1 + (value2 * 2))) {
        if (!(static_cast<uint64_t>((static_cast<int64_t>((callResult1 - value1)) >> 1)) == 0)) {
            return value1 + ((static_cast<uint64_t>((static_cast<int64_t>((callResult1 - value1)) >> 1)) + value4) * 2);
        }
        return value1;
    }
    return value1;
}

// @f4 0x1426b5ac0
namespace ns_bnet_UrlUtil_ImplFindEndpoint_char {
struct SubString {
    char* begin;
    size_t size;
    SubString(const SubString& rhs_) { begin = rhs_.begin; size = rhs_.size; }
    SubString() {}
};

extern "C" char* bnet_UrlUtil_ImplFindDomainStart_char(SubString* __restrict s);

SubString bnet_UrlUtil_ImplFindEndpoint_char(SubString url)
{
    SubString local;
    (&local.begin)[0] = url.begin;
    (&local.size)[0] = url.size;

    char* __restrict start = bnet_UrlUtil_ImplFindDomainStart_char(&local);

    char* slash = start;
    auto t1 = url.size;
    char* end = (&url.begin)[0] + (t1);
    while (slash != end && *slash != '/') {
        ++slash;
    }

    if (slash == (&url.begin)[0] + (&url.size)[0] || slash == (&url.begin)[0] + (&url.size)[0] - 1) {
        SubString result;
        (&result.size)[0] = 0;
        result.begin = 0;
        return result;
    }

    char* colon = start;
    while (colon != end && *colon != ':') {
        ++colon;
    }

    SubString result;
    if (colon == (&url.begin)[0] + (&url.size)[0]) {
        result.begin = slash;
        result.size = (&url.size)[0] - (size_t)(slash - (&url.begin)[0]);
        return result;
    }

    result.begin = start;
    result.size = (size_t)(colon - slash) - 1;
    return result;
}
}   // namespace ns_bnet_UrlUtil_ImplFindEndpoint_char

// @f4 0x1426b5b90
namespace ns_bnet_UrlUtil_ImplFindEndpoint_wchar_t {
// src: older-build PDB symbols (bnet::UrlUtil::ImplFindEndpoint<wchar_t>, bnet::BasicSubString)
namespace bnet
{
    template <class T>
    class BasicSubString
    {
    public:
        BasicSubString() : pData(0), uiLength(0) {}
        BasicSubString(const BasicSubString& arOther) : pData(arOther.pData), uiLength(arOther.uiLength) {}
        BasicSubString(const T* apData, size_t auiLength) : pData(apData), uiLength(auiLength) {}
        const T* begin() const { return pData; }
        const T* end() const { return pData + uiLength; }

        const T* pData;
        size_t uiLength;
    };
}

const wchar_t* bnet_UrlUtil_ImplFindDomainStart_wchar_t(bnet::BasicSubString<wchar_t> aUrl);

namespace bnet
{
    namespace UrlUtil
    {
        BasicSubString<wchar_t> ImplFindEndpoint(BasicSubString<wchar_t> aUrl)
        {
            const wchar_t* pStart = bnet_UrlUtil_ImplFindDomainStart_wchar_t(aUrl);
            const wchar_t* pSlash = std::find(pStart, aUrl.end(), L'/');
            if (pSlash == aUrl.end() || pSlash == aUrl.end() - 1)
                return BasicSubString<wchar_t>();

            const wchar_t* pColon = std::find(pStart, aUrl.end(), L':');
            if (pColon == aUrl.end())
                return BasicSubString<wchar_t>(pSlash, aUrl.end() - pSlash);

            return BasicSubString<wchar_t>(pStart, pColon - (pSlash + 1)); // Q14: grouping of the length subtraction
        }
    }
}
}   // namespace ns_bnet_UrlUtil_ImplFindEndpoint_wchar_t

// @f4 0x1426b5c70
namespace ns_bnet_UrlUtil_ImplFindPort_char {
// A run of characters: where it starts and how long it is.
struct StringSpan
{
    const char* data;
    size_t length;
};

// src: PC_PDB_2019 0x1426b59e0
extern "C" const char* bnet_UrlUtil_ImplFindDomainStart_char(StringSpan* a_span);

// Splits a span at the colon that follows the prefix the first call skips over: what follows the colon is
// returned, or an empty span when there is no such colon.
// src: PC_PDB_2019 0x1426b5c70
StringSpan bnet_UrlUtil_ImplFindPort_char(const StringSpan* a_input)
{
    StringSpan result;
    StringSpan span = { a_input->data, a_input->length };
    const char* p = bnet_UrlUtil_ImplFindDomainStart_char(&span);
    while (p != a_input->data + a_input->length && *p != ':')
        ++p;

    if (p == a_input->data + a_input->length)
    {
        result.data = 0;
        result.length = 0;
    }
    else
    {
        result.data = p + 1;
        result.length = (size_t)(a_input->data + a_input->length - p - 1);
    }

    return result;
}
}   // namespace ns_bnet_UrlUtil_ImplFindPort_char

// @f4 0x1426b5d00
namespace ns_bnet_UrlUtil_ImplFindPort_wchar_t {
struct WStringView
{
    WStringView() : data(0), size(0) {}
    WStringView(const wchar_t* d, size_t n) : data(d), size(n) {}
    const wchar_t* begin() const { return data; }
    const wchar_t* end() const { return data + size; }

    const wchar_t* data;
    size_t size;
};

const wchar_t* bnet_UrlUtil_ImplFindDomainStart_wchar_t(const WStringView& text);

WStringView bnet_UrlUtil_ImplFindPort_wchar_t(const WStringView& text)
{
    const wchar_t* p = bnet_UrlUtil_ImplFindDomainStart_wchar_t(WStringView(text.data, text.size));
    for (; p != text.end(); ++p)
    {
        if (*p == L':')
            break;
    }
    if (p == text.end())
        return WStringView();
    return WStringView(p + 1, text.end() - (p + 1));
}
}   // namespace ns_bnet_UrlUtil_ImplFindPort_wchar_t

// @f4 0x1426b5da0
namespace ns_bnet_UrlUtil_ImplFindProtocol_char {
extern "C" void* bnet_UrlUtil_FindProtocol_data;
extern "C" void* bnet_UrlUtil_FindProtocol_data_2;
extern "C" void* std_search_char_wchar_t(void* begin, void* end, void* a, void* b);

struct Range {
    void* begin;
    void* end;
};

struct Result {
    void* ptr;
    void* size;
};

extern "C" Result* bnet_UrlUtil_ImplFindProtocol_char(Result* result, Range* range)
{
    uint8_t* begin = static_cast<uint8_t*>(range->begin);
    uint8_t* end = begin + reinterpret_cast<uintptr_t>(range->end);
    uint8_t* r8 = static_cast<uint8_t*>(bnet_UrlUtil_FindProtocol_data);
    uint8_t* rax = static_cast<uint8_t*>(bnet_UrlUtil_FindProtocol_data_2);
    uint8_t* r9 = r8 + reinterpret_cast<uintptr_t>(rax) * 2;
    uint8_t* found = static_cast<uint8_t*>(std_search_char_wchar_t(begin, end, r8, r9));
    if (found == end) {
        result->ptr = nullptr;
        result->size = nullptr;
    } else {
        result->ptr = begin;
        result->size = reinterpret_cast<void*>(found - begin);
    }
    return result;
}
}   // namespace ns_bnet_UrlUtil_ImplFindProtocol_char

// @f4 0x1426b5e10
namespace ns_bnet_UrlUtil_ImplFindProtocol_wchar_t {
struct Range
{
    uint16_t* begin;
    uint64_t count;
};

extern uint16_t* bnet_UrlUtil_FindProtocol_data;
extern uint64_t bnet_UrlUtil_FindProtocol_data_2;

uint16_t* std_search_wchar_t_wchar_t(uint16_t* firstBegin, uint16_t* firstEnd, uint16_t* secondBegin, uint16_t* secondEnd);

Range* bnet_UrlUtil_ImplFindProtocol_wchar_t(Range* result, const Range* source)
{
    uint16_t* begin = source->begin;
    uint64_t count = source->count;
    uint16_t* otherBegin = bnet_UrlUtil_FindProtocol_data;
    uint16_t* end = begin + count;
    uint64_t otherCount = bnet_UrlUtil_FindProtocol_data_2;
    uint16_t* otherEnd = otherBegin + otherCount;
    uint16_t* mismatch = std_search_wchar_t_wchar_t(begin, end, otherBegin, otherEnd);
    if (mismatch == end)
    {
        result->begin = NULL;
        result->count = 0;
    }
    else
    {
        result->begin = begin;
        result->count = mismatch - begin;
    }
    return result;
}
}   // namespace ns_bnet_UrlUtil_ImplFindProtocol_wchar_t

// @f4 0x1426b6270
namespace ns_bnet_UrlUtil_FindDomain_char {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindDomain_char(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindDomain_char(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindDomain_char(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindDomain_char

// @f4 0x1426b62a0
namespace ns_bnet_UrlUtil_FindDomain_wchar_t {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindDomain_wchar_t(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindDomain_wchar_t(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindDomain_wchar_t(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindDomain_wchar_t

// @f4 0x1426b62d0
namespace ns_bnet_UrlUtil_FindEndpoint_char {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindEndpoint_char(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindEndpoint_char(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindEndpoint_char(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindEndpoint_char

// @f4 0x1426b6300
namespace ns_bnet_UrlUtil_FindEndpoint_wchar_t {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindEndpoint_wchar_t(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindEndpoint_wchar_t(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindEndpoint_wchar_t(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindEndpoint_wchar_t

// @f4 0x1426b6330
namespace ns_bnet_UrlUtil_FindPort_char {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindPort_char(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindPort_char(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindPort_char(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindPort_char

// @f4 0x1426b6360
namespace ns_bnet_UrlUtil_FindPort_wchar_t {
struct Pair {
    uint64_t first;
    uint64_t second;
};

void bnet_UrlUtil_ImplFindPort_wchar_t(Pair* self, Pair* src);

Pair* bnet_UrlUtil_FindPort_wchar_t(Pair* self, const Pair* rhs)
{
    Pair tmp;
    tmp.first = rhs->first;
    tmp.second = rhs->second;
    bnet_UrlUtil_ImplFindPort_wchar_t(self, &tmp);
    return self;
}
}   // namespace ns_bnet_UrlUtil_FindPort_wchar_t

// @f4 0x1426b6390
namespace ns_bnet_UrlUtil_FindProtocol_char {
extern "C" void* bnet_UrlUtil_FindProtocol_data;
extern "C" void* bnet_UrlUtil_FindProtocol_data_2;
extern "C" void* std_search_char_wchar_t(void* begin, void* end, void* a, void* b);

struct Range {
    void* begin;
    void* end;
};

struct Result {
    void* ptr;
    void* size;
};

extern "C" Result* bnet_UrlUtil_FindProtocol_char(Result* result, Range* range)
{
    uint8_t* begin = static_cast<uint8_t*>(range->begin);
    uint8_t* end = begin + reinterpret_cast<uintptr_t>(range->end);
    uint8_t* r8 = static_cast<uint8_t*>(bnet_UrlUtil_FindProtocol_data);
    uint8_t* rax = static_cast<uint8_t*>(bnet_UrlUtil_FindProtocol_data_2);
    uint8_t* r9 = r8 + reinterpret_cast<uintptr_t>(rax) * 2;
    uint8_t* found = static_cast<uint8_t*>(std_search_char_wchar_t(begin, end, r8, r9));
    if (found == end) {
        result->ptr = nullptr;
        result->size = nullptr;
    } else {
        result->ptr = begin;
        result->size = reinterpret_cast<void*>(found - begin);
    }
    return result;
}
}   // namespace ns_bnet_UrlUtil_FindProtocol_char

// @f4 0x1426b6400
namespace ns_bnet_UrlUtil_FindProtocol_wchar_t {
struct Range
{
    uint16_t* begin;
    uint64_t count;
};

extern uint16_t* bnet_UrlUtil_FindProtocol_data;
extern uint64_t bnet_UrlUtil_FindProtocol_data_2;

uint16_t* std_search_wchar_t_wchar_t(uint16_t* firstBegin, uint16_t* firstEnd, uint16_t* secondBegin, uint16_t* secondEnd);

Range* bnet_UrlUtil_FindProtocol_wchar_t(Range* result, const Range* source)
{
    uint16_t* begin = source->begin;
    uint64_t count = source->count;
    uint16_t* otherBegin = bnet_UrlUtil_FindProtocol_data;
    uint16_t* end = begin + count;
    uint64_t otherCount = bnet_UrlUtil_FindProtocol_data_2;
    uint16_t* otherEnd = otherBegin + otherCount;
    uint16_t* mismatch = std_search_wchar_t_wchar_t(begin, end, otherBegin, otherEnd);
    if (mismatch == end)
    {
        result->begin = NULL;
        result->count = 0;
    }
    else
    {
        result->begin = begin;
        result->count = mismatch - begin;
    }
    return result;
}
}   // namespace ns_bnet_UrlUtil_FindProtocol_wchar_t
