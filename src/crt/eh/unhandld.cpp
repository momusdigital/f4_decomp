// Functions of crt/eh/unhandld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937c20  VC/crt_bld/self_64_amd64/crt/prebuild/eh/unhandld.cpp:37
__declspec(noreturn) void terminate_2();

// Terminates (terminate_2) on a C++ exception (magic 0x19930520..22 or 0x1994000); otherwise 0.
LONG __CxxUnhandledExceptionFilter(EXCEPTION_POINTERS* pPtrs)
{
    EXCEPTION_RECORD* record = pPtrs->ExceptionRecord;
    if (record->ExceptionCode == 0xE06D7363 && record->NumberParameters == 4) {
        DWORD magic = static_cast<DWORD>(record->ExceptionInformation[0]);
        if (magic - 0x19930520 <= 2 || magic == 0x1994000) {
            terminate_2();
        }
    }
    return 0;
}

// @f4 0x142937c58  VC/crt_bld/self_64_amd64/crt/prebuild/eh/unhandld.cpp:56
uint64_t crtSetUnhandledExceptionFilter(uint64_t);

extern unsigned char CxxUnhandledExceptionFilter[];

uint32_t CxxSetUnhandledExceptionFilter()
{
    crtSetUnhandledExceptionFilter(reinterpret_cast<uintptr_t>(CxxUnhandledExceptionFilter));
    return 0;
}
