// Functions of Scaleform/kernel/SF_Debug in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>

// @f4 0x1421cb6b0  Scaleform/kernel/SF_Debug.cpp:24
namespace Scaleform {

class LogMessageId
{
public:
    int Id;
    LogMessageId() : Id(0) {}
    LogMessageId(LogMessageId const& other) : Id(other.Id) {}
};

class Log
{
public:
    virtual ~Log();
    virtual void LogMessageVarg(LogMessageId id, char const* fmt, char* args);
    static void DefaultLogMessageVarg(LogMessageId id, char const* fmt, char* args);
};

void LogDebugMessage(LogMessageId id, char const* fmt, ...);

} // namespace Scaleform

extern "C" Scaleform::Log* Scaleform_Log_GetGlobalLog();

// src: PC_PDB_2019 0x1421cb6b0
void Scaleform::LogDebugMessage(LogMessageId id, char const* fmt, ...)
{
    Scaleform::Log* log = Scaleform_Log_GetGlobalLog();
    char* args;
    __va_start(&args, fmt);
    if (log)
        log->LogMessageVarg(id, fmt, args);
    else
        Scaleform::Log::DefaultLogMessageVarg(id, fmt, args);
}
