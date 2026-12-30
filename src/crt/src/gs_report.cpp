// Functions of crt/src/gs_report in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937370  VC/crt_bld/self_64_amd64/crt/src/gs_report.c:64
extern "C" void __cdecl __crt_debugger_hook(int reserved);
extern "C" LONG __cdecl __crtUnhandledException(EXCEPTION_POINTERS* pointers);
extern "C" void __cdecl __crtTerminateProcess(UINT code);
extern int DebuggerWasPresent;

// Reports the unhandled exception (with the debugger hook), then terminates with STATUS_STACK_BUFFER_OVERRUN.
void raise_securityfailure(EXCEPTION_POINTERS* ExceptionPointers)
{
    DebuggerWasPresent = IsDebuggerPresent();
    __crt_debugger_hook(1);
    __crtUnhandledException(ExceptionPointers);
    if (!DebuggerWasPresent) {
        __crt_debugger_hook(1);
    }
    __crtTerminateProcess(0xC0000409);
}

// @f4 0x142937490  VC/crt_bld/self_64_amd64/crt/src/gs_report.c:480
struct Value {
    uint64_t x;
};

void* report_securityfailure(uint64_t);

void* report_rangecheckfailure(Value v)
{
    return report_securityfailure(8);
}
