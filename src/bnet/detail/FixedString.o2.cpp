// Functions of bnet/detail/FixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <xutility>
#include <type_traits>
#include "BSSpinLock.h"
#include <string.h>
#include <memory>
#include <utility>
#include <stdarg.h>
#include <stddef.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x1425e9dc0
namespace ns_bnet_impl_detail_FixedString_Append_char_256_1 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x100];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xff);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256_1

// @f4 0x1425f3690
namespace ns_bnet_impl_detail_FixedString_Append_257_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR;

extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int aLevel, const char* aCategory, const char* aMessage);

struct FixedString {
    size_t reserved;
    size_t length;
    char buffer[0x100];
};

void bnet_impl_detail_FixedString_Append_257_0_uint64(FixedString* self, const char* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        if (self->length + count > 0x100) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
        }

        const size_t available = 0x100 - self->length;
        const size_t toCopy = std::min(available, count);
        memcpy(self->buffer + self->length, source, toCopy);
        self->length += toCopy;
        self->buffer[self->length] = 0;
    } else {
        if (count && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_257_0_uint64

// @f4 0x1425fa5e0
namespace ns_bnet_impl_detail_FixedString_Append_37_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct LocalFixedString {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x25];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void LocalFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x24)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x24) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_37_0

// @f4 0x1425fc510
namespace ns_bnet_impl_detail_FixedString_Append_char_512_0_uint64 {
// src: PC_PDB_2019 0x1425fc510 -- bnet::FixedString append
// (name inferred from the "Appending FixedString with nullptr" literal)

extern "C" {
    extern void* const bnet_Logger_s_logFct;
    extern int bnet_Logger_s_minSeverity;
    extern int bnet_Logger_s_maxDetail;
    extern char const str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
}

namespace bnet {

class BdkMemoryLogT;

enum LoggerSeverity {
    LoggerSeverity_Info = 0,
    LoggerSeverity_Warning = 4,
};

class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity severity, char const* format, ...);
};

} // namespace bnet

struct LocalFixedString {
    uint64_t m_pad00;
    size_t   m_length;
    char     m_data[0x200];
};

void bnet_impl_detail_FixedString_Append_char_512_0_uint64(LocalFixedString* self, char const* source, size_t count)
{
    if (source) {
        if (!count)
            return;

        size_t room = 0x1ff - self->m_length;
        size_t n = std::min(room, count);
        memcpy(self->m_data + self->m_length, source, n);
        self->m_length += n;
        self->m_data[self->m_length] = 0;
    } else {
        if (!count)
            return;
        if (bnet_Logger_s_logFct && (int)bnet_Logger_s_minSeverity <= 4 && (int)bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>(
                bnet::LoggerSeverity_Warning, str_FixedString_Warning_s_Add_BNET_FIXED_STR,
                "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_512_0_uint64

// @f4 0x14260cfb0
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_48_uint64 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 48 characters in place; longer contents move to a heap block.
struct FixedString48
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x30];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x30 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString48* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(FixedString48* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_48_uint64

// @f4 0x14260d230
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// A wide string with room for 4048 characters in place; longer contents move to a heap block.
struct FixedString4048
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0xfd0];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0xfd0 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString48 layout, whose header
// fields this string shares.
struct FixedString48;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString48* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64(FixedString4048* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString4048::ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(reinterpret_cast<FixedString48*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString4048::ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString4048::ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_4048_uint64

// @f4 0x142610940
namespace ns_bnet_impl_detail_FixedString_resize_41_0 {
// bnet_impl_detail_FixedString_resize_41_0: 154 bytes.  // src: reasoned (DynFixedString family; sibling 0x1426123e0)
// Resize a fixed-capacity (0x28) string to n bytes.

typedef struct {
    void*  m_p;
    size_t m_len;
    char   m_buf[0x28];
} D;

void bnet_impl_detail_FixedString_resize_41_0(D* self, size_t n)
{
    size_t cap = 0x28;
    const size_t& clamped = std::min(n, cap);
    if (clamped > cap) {
        memcpy(0, self->m_buf, self->m_len + 1);
    } else if (clamped > self->m_len) {
        memset(self->m_buf + self->m_len, 0, clamped - self->m_len + 1);
    } else {
        self->m_buf[clamped] = 0;
    }

    self->m_len = clamped;
}
}   // namespace ns_bnet_impl_detail_FixedString_resize_41_0

// @f4 0x1426123e0
namespace ns_bnet_impl_detail_FixedString_Append_16_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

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

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_16_0

// @f4 0x14261f610
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_256_uint64 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 256 characters in place; longer contents move to a heap block.
struct FixedString256
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x100];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x100 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString256* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_256_uint64(FixedString256* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_256_uint64

// @f4 0x14263b690
namespace ns_bnet_impl_detail_FixedString_operator_lt {
int bnet_impl_StringUtil_Compare_char_uint64(const char* a, const char* b, size_t n);

// bnet fixed-capacity string: heap vector when grown, inline buffer otherwise (see work/0x14261ad70)
struct FixedString
{
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;   // 0x00
    size_t m_length;            // 0x18
    char m_buffer[1];           // 0x20
};

// operator<: compares the strings including the terminator.
bool bnet_impl_detail_FixedString_operator_lt(const FixedString& a, const FixedString& b)
{
    return bnet_impl_StringUtil_Compare_char_uint64(a.c_str(), b.c_str(), std::min(a.length() + 1, b.length() + 1)) < 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_lt

// @f4 0x142644ce0
namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_128 {
// src: reasoned name unknown; kept as the placeholder.
// Equality of two wide strings with small-buffer storage: same length, then the same characters.

int bnet_impl_StringUtil_Compare_wchar_t(const wchar_t* left, const wchar_t* right, size_t count);

struct WideString
{
    wchar_t* heapBegin;
    void* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t local[1];

    const wchar_t* Data() const
    {
        const wchar_t* data = heapBegin;
        if ((size_t)(heapEnd - heapBegin) <= 0)
            data = local;
        return data;
    }

    bool bnet_impl_detail_FixedString_operator_eq_wchar_t_128(const WideString& other) const;
};

bool WideString::bnet_impl_detail_FixedString_operator_eq_wchar_t_128(const WideString& other) const
{
    if (length == other.length && bnet_impl_StringUtil_Compare_wchar_t(Data(), other.Data(), std::min(length + 1, other.length + 1)) == 0)
        return true;
    return false;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_128

// @f4 0x142644e60
namespace ns_bnet_impl_detail_FixedString_Append_2048_uint64 {
// A string whose content stays in an inline buffer until it outgrows it; longer
// text moves into a heap block described by its begin, end and capacity pointers.
// src: STRING "Appending FixedString with nullptr"
class FixedString
{
public:
    void Append(const char* src, size_t len);

    // Characters that fit without touching the heap block.
    size_t MaxLength() const
    {
        size_t capacity = m_pHeapCapacity - m_pHeapBegin;
        return capacity != 0 ? capacity - 1 : kInlineCapacity;
    }

private:
    enum { kInlineCapacity = 0x7FF };

    char* m_pHeapBegin;    // 0x00
    char* m_pHeapEnd;      // 0x08
    char* m_pHeapCapacity; // 0x10
    size_t m_uiLength;     // 0x18
    char m_inline[0x800];  // 0x20
};

// Reports a formatting problem through the engine's warning channel.
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* category, const char* message);
// Grows the heap block so that it can hold newSize characters and a terminator.
void std_vector_char_bnet_impl_StdAllocator_char_resize(FixedString* string, size_t newSize);

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];

static __forceinline void Warn(const char* message)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, message);
}

void FixedString::Append(const char* src, size_t len)
{
    if (src == NULL || len == 0) {
        if (len != 0)
            Warn("Appending FixedString with nullptr");
        return;
    }

    size_t newLength = m_uiLength + len;
    bool onHeap = m_pHeapCapacity - m_pHeapBegin != 0;

    if (onHeap || newLength > MaxLength()) {
        std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLength + 1);
        if (!onHeap) {
            Warn(str_FixedString_size_exceeded_original_capac);
            memcpy(m_pHeapBegin, m_inline, m_uiLength + 1);
            m_inline[0] = 0;
        }
        memcpy(m_pHeapBegin + m_uiLength, src, len);
        m_pHeapBegin[newLength] = 0;
        m_uiLength = newLength;
        return;
    }
    if (MaxLength() < newLength)
        Warn("Source is bigger than available space on buffer");
    size_t count = std::min(MaxLength() - m_uiLength, len);
    memcpy(m_inline + m_uiLength, src, count);
    m_uiLength += count;
    m_inline[m_uiLength] = 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_2048_uint64

// @f4 0x142645050
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_128 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 128 characters in place; longer contents move to a heap block.
struct FixedString128
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x80];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x80 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString128* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_128(FixedString128* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_128

// @f4 0x142648820
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_49 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// A wide string with room for 49 characters in place; longer contents move to a heap block.
struct FixedString49
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x31];

    // Whether messages of this level are written.
    static bool ShouldLog(int level)
    {
        return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
    }

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x31 - 1;
    }
};

// The heap-growth routine is shared by every string size; it is declared on the FixedString128 layout, whose header
// fields this string shares.
struct FixedString128;
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString128* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_49(FixedString49* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && FixedString49::ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(reinterpret_cast<FixedString128*>(string), newLength + 1);
                if (!onHeap)
                {
                    if (FixedString49::ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && FixedString49::ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_49

// @f4 0x142665bb0
namespace ns_bnet_impl_detail_FixedString_Append_64_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct LocalDynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(LocalDynFixedString* self, size_t needed);

void LocalDynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_64_0

// @f4 0x142673c00
namespace ns_bnet_impl_detail_FixedString_Append_50_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x32];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x31);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_50_0

// @f4 0x14267ef10
namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64 {
// Logging switches and the category tag the string code reports under.
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const uint8_t str_FixedString_Warning_s_Add_BNET_FIXED_STR;
extern const char str_FixedString_size_exceeded_original_capac[];

void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= level && bnet_Logger_s_maxDetail >= 0;
}

// A wide string with room for 2000 characters in place; longer contents move to a heap block.
struct FixedString2000
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x7d0];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x7d0 - 1;
    }
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(FixedString2000* string, size_t capacity);

// Appends count characters from source.
void bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64(FixedString2000* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_FixedString_size_exceeded_original_capac);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return bnet_Logger_Log_bnet_BdkMemoryLogT(4, &str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_wchar_t_2000_uint64

// @f4 0x142682310
namespace ns_bnet_impl_detail_FixedString_Append_4_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct LocalFixedString {
    uint64_t m_header;
    size_t m_length;
    char m_buf[0x4];

    // src: reasoned name (append character range to fixed-capacity string buffer)
    void Append(const char* src, size_t count);
};

void LocalFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        if (m_length + count > static_cast<size_t>(0x3)) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Source is bigger than available space on buffer");
            }
        }
        size_t copyLen = std::min(static_cast<size_t>(0x3) - m_length, count);
        memcpy(m_buf + m_length, src, copyLen);
        m_length += copyLen;
        m_buf[m_length] = '\0';
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4_0

// @f4 0x142684670
namespace ns_bnet_impl_detail_FixedString_Append_4000_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xfa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf9f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_4000_0_uint64

// @f4 0x142689220
namespace ns_bnet_impl_detail_FixedString_Append_32_0_uint64 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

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

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_32_0_uint64

// @f4 0x142691140
namespace ns_bnet_impl_detail_FixedString_Append_1000_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x3e8];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3e7);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_1000_0

// @f4 0x1426cdaa0
namespace ns_bnet_impl_detail_FixedString_Append_6000_0 {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* tag, const char* msg);

struct DynFixedString {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x1770];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x176f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void std_vector_char_bnet_impl_StdAllocator_char_resize(DynFixedString* self, size_t needed);

void DynFixedString::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_6000_0

// @f4 0x1426d8940
namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_48 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const uint16_t* text);
int bnet_impl_StringUtil_Compare_wchar_t(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool bnet_impl_detail_FixedString_operator_eq_wchar_t_48(const uint16_t* text) const;
};

bool WideTextBuffer::bnet_impl_detail_FixedString_operator_eq_wchar_t_48(const uint16_t* text) const
{
    return bnet_impl_StringUtil_Compare_wchar_t(GetText(), text, std::min(length + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1)) == 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_48

// @f4 0x1426d89b0
namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_4048 {
// Compares a 16-bit character string, terminator included, with the text this buffer holds
// (heap storage when it has any, otherwise the inline buffer). Returns true when they are equal.
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const uint16_t* text);
int bnet_impl_StringUtil_Compare_wchar_t(const uint16_t* left, const uint16_t* right, size_t count);

struct WideTextBuffer
{
    uint16_t* first;
    uint16_t* unk08;
    uint16_t* last;
    size_t length;
    uint16_t local[1];

    size_t Size() const { return last - first; }
    const uint16_t* GetText() const { return Size() > 0 ? first : local; }
    bool bnet_impl_detail_FixedString_operator_eq_wchar_t_4048(const uint16_t* text) const;
};

bool WideTextBuffer::bnet_impl_detail_FixedString_operator_eq_wchar_t_4048(const uint16_t* text) const
{
    return bnet_impl_StringUtil_Compare_wchar_t(GetText(), text, std::min(length + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1)) == 0;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_eq_wchar_t_4048

// @f4 0x1426d8b70
namespace ns_bnet_impl_detail_FixedString_Compare_48 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* source);
void bnet_impl_StringUtil_Compare_wchar_t(wchar_t* destination, const wchar_t* source, size_t count);

void bnet_impl_detail_FixedString_Compare_48(WideStringBuffer* buffer, const wchar_t* source)
{
    return bnet_impl_StringUtil_Compare_wchar_t(buffer->data(), source, std::min(buffer->capacity + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(source) + 1));
}
}   // namespace ns_bnet_impl_detail_FixedString_Compare_48

// @f4 0x1426d8be0
namespace ns_bnet_impl_detail_FixedString_Compare_4048 {
// src: reasoned layout for a wide string with inline storage
struct WideStringBuffer {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* storageEnd;
    size_t capacity;
    wchar_t inlineBuffer[1];

    size_t allocatedCapacity() const
    {
        return static_cast<size_t>(storageEnd - begin);
    }

    wchar_t* data()
    {
        if (allocatedCapacity() > 0) {
            return begin;
        }
        return inlineBuffer;
    }
};

size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* source);
void bnet_impl_StringUtil_Compare_wchar_t(wchar_t* destination, const wchar_t* source, size_t count);

void bnet_impl_detail_FixedString_Compare_4048(WideStringBuffer* buffer, const wchar_t* source)
{
    return bnet_impl_StringUtil_Compare_wchar_t(buffer->data(), source, std::min(buffer->capacity + 1, bnet_impl_StringUtil_CodePointLength_wchar_t(source) + 1));
}
}   // namespace ns_bnet_impl_detail_FixedString_Compare_4048
