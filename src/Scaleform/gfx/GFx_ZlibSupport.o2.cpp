// Functions of Scaleform/gfx/GFx_ZlibSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1422e5810  Scaleform/gfx/GFx_Log.h:244
struct LogMessageId { unsigned int Id; LogMessageId(unsigned int i) : Id(i) {} };

class Log
{
public:
    virtual void v0();
    virtual void LogMessageVarg(const LogMessageId& type, const char* pfmt, va_list argList);
};

class LogBase_Stream
{
public:
    virtual void vfn0();
    void Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogError(const char* pfmt, ...) const;
};

Log* Scaleform_GFx_Stream_GetLog(const LogBase_Stream* self);

void LogBase_Stream::Scaleform_GFx_LogBase_Scaleform_GFx_Stream_LogError(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Log* log = Scaleform_GFx_Stream_GetLog(this);
    if (log)
        log->LogMessageVarg(LogMessageId(0x31000), pfmt, argList);
    va_end(argList);
}
