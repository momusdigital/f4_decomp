// Functions of bnet/Logger in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1425a7380
namespace ns_bnet_Logger_Log {
// src: reasoned (bnet log level names "None".."Critical")
const char* bnet_ToString_LoggerSeverity(int level);
// src: reasoned (bnet log output: level, category, prefix text, prefix length, format, arguments)
void bnet_Logger_vLog(int level, int category, const char* prefix, unsigned __int64 prefixLength, const char* format, char* args);

extern void* bnet_Logger_s_logFct;    // log callback installed by the client

// src: reasoned (small printf-formatted text buffer, 100 chars)
struct LogPrefixBuffer
{
    LogPrefixBuffer() : m_length(0) { m_text[0] = 0; }

    LogPrefixBuffer& bnet_impl_detail_FixedString_format_100_0(const char* format, ...);

    const char* m_overflow;          // 00 (not used here)
    unsigned __int64 m_length;       // 08
    char m_text[100];                // 10
};

// src: reasoned (the format string "%s Log (%s): " builds the prefix "<source> Log (<level>): ")
void LogWithSourcePrefix(int level, int category, const char* source, const char* format, char* args)
{
    if (bnet_Logger_s_logFct)
    {
        LogPrefixBuffer prefix;
        prefix.bnet_impl_detail_FixedString_format_100_0("%s Log (%s): ", source, bnet_ToString_LoggerSeverity(level));
        bnet_Logger_vLog(level, category, prefix.m_text, prefix.m_length, format, args);
    }
}
}   // namespace ns_bnet_Logger_Log

// @f4 0x1425a7430
namespace ns_bnet_Logger_Log_wchar_t {
// bnet_Logger_Log_wchar_t: 289 bytes.
// src: reasoned -- logger helper in the f4blk_gs.cpp unit.

extern "C" {
    extern void* bnet_Logger_s_logFct;
    extern char const str_s_Log_s[];
    size_t bnet_impl_StringUtil_CodePointLength_char(char const* text);
    void bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* dst, char const* text, size_t length);
    char* bnet_ToString_LoggerSeverity(int level);
    void bnet_impl_detail_FixedString_format_wchar_t_100(void* dst, char const* format, wchar_t const* a, wchar_t const* b);
    void bnet_Logger_vLog_wchar_t(int level, int severity, wchar_t const* text, size_t length,
                       void* arg5, void* arg6);
}

typedef struct {
    void* m_ptr;
    size_t m_length;
    wchar_t m_buffer[40];
} FixedString;

typedef struct {
    FixedString first;
    FixedString second;
    FixedString joined;
    char reserved[128];
} LogStrings;

// src: reasoned
void bnet_Logger_Log_wchar_t(int level, int severity, char const* text, void* arg5, void* arg6)
{
    LogStrings ls;

    if (bnet_Logger_s_logFct == 0)
        return;

    ls.first.m_length = 0;
    ls.first.m_buffer[0] = 0;
    bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(&ls.first, text, bnet_impl_StringUtil_CodePointLength_char(text) + 1);

    char* levelName = bnet_ToString_LoggerSeverity(level);
    ls.second.m_length = 0;
    ls.second.m_buffer[0] = 0;
    bnet_impl_FixedWString_40_0_0_bnet_impl_StdAllocator_wchar_t_Set_uint64(&ls.second, levelName, bnet_impl_StringUtil_CodePointLength_char(levelName) + 1);

    ls.joined.m_length = 0;
    ls.joined.m_buffer[0] = 0;
    bnet_impl_detail_FixedString_format_wchar_t_100(&ls.joined, str_s_Log_s, ls.first.m_buffer, ls.second.m_buffer);

    bnet_Logger_vLog_wchar_t(level, severity, ls.joined.m_buffer, ls.joined.m_length, arg5, arg6);
}
}   // namespace ns_bnet_Logger_Log_wchar_t

// @f4 0x1425a7ad0
// bnet_Logger_sLog: 101 bytes.
// src: reasoned

extern "C" {
    extern void (*bnet_Logger_s_logFct)(int, int, const char*);
    size_t bnet_impl_StringUtil_WCharToChar(char* dst, size_t dst_size, const wchar_t* src, size_t max);
}

// src: reasoned
void bnet_Logger_sLog(int a1, int a2, const wchar_t* a3)
{
    char buffer[2048];
    bnet_impl_StringUtil_WCharToChar(buffer, 2048, a3, 2048);
    bnet_Logger_s_logFct(a1, a2, buffer);
}

// @f4 0x1425a7c70
// src: REASONED

// The two helpers below build a line of text: the first sizes/fills the leading part of the buffer, the
// second appends the caller's part. Neither is named in the shared symbols, so they keep their address
// names. The sink is a function pointer reached through global storage.
void bnet_impl_StringUtil_SafeCopy_char(const void* source, char* buffer, size_t size, size_t used);
int bnet_impl_StringUtil_vsnprintf(char* buffer, size_t size, const void* first, const void* second);
extern void (*bnet_Logger_s_logFct)(int first, int second, const char* text);

void bnet_Logger_vLog(int first, int second, const void* source, size_t used, const void* firstArg,
                   const void* secondArg)
{
    char buffer[0x800];

    bnet_impl_StringUtil_SafeCopy_char(source, buffer, 0x800, used);
    int appended = bnet_impl_StringUtil_vsnprintf(buffer + used, 0x800 - used, firstArg, secondArg);

    size_t end = used + appended;
    if (end > 0x7fe)
        end = 0x7fe;

    buffer[end] = '\n';
    buffer[end + 1] = '\0';

    bnet_Logger_s_logFct(first, second, buffer);
}

// @f4 0x1425a7d40
namespace ns_bnet_Logger_vLog_wchar_t {
void bnet_impl_StringUtil_SafeCopy_wchar_t(const void* source, wchar_t* dest, size_t capacity);
int bnet_impl_StringUtil_vsnwprintf(wchar_t* dest, size_t capacity, const void* format, void* args);
void bnet_impl_StringUtil_WCharToChar(char* dest, size_t destCapacity, const wchar_t* source, size_t sourceCapacity);

typedef void (*LogCallback)(int, int, const char*);
extern LogCallback bnet_Logger_s_logFct;

void bnet_Logger_vLog_wchar_t(int category, int level, const void* source, size_t prefixLength, const void* format, void* args)
{
    wchar_t wideBuffer[0x800];
    char narrowBuffer[0x800];

    bnet_impl_StringUtil_SafeCopy_wchar_t(source, wideBuffer, 0x800);
    int written = bnet_impl_StringUtil_vsnwprintf(wideBuffer + prefixLength, 0x800 - prefixLength, format, args);
    size_t length = prefixLength + written;
    if (length > 0x7fe)
        length = 0x7fe;
    wideBuffer[length] = L'\n';
    wideBuffer[length + 1] = L'\0';
    bnet_impl_StringUtil_WCharToChar(narrowBuffer, 0x800, wideBuffer, 0x800);
    bnet_Logger_s_logFct(category, level, narrowBuffer);
}
}   // namespace ns_bnet_Logger_vLog_wchar_t
