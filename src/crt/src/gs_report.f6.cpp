// Functions of crt/src/gs_report in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1429373bc  VC/crt_bld/self_64_amd64/crt/src/gs_report.c:129
extern "C" void __crtCapturePreviousContext(void* context);
extern "C" uint64_t __security_cookie;

extern uint8_t GS_ContextRecord[];
extern uint64_t GS_ContextRecord_Rip;
extern uint64_t GS_ContextRecord_Rsp;
extern uint64_t GS_ExceptionRecord_ExceptionAddress;
extern uint64_t GS_ContextRecord_Rcx;
extern uint32_t GS_ExceptionRecord;
extern uint32_t GS_ExceptionRecord_ExceptionFlags;
extern uint32_t GS_ExceptionRecord_NumberParameters;
extern uint64_t GS_ExceptionRecord_ExceptionInformation_0[];
extern uint64_t security_cookie_complement;
extern uint8_t GS_ExceptionPointers[];

void raise_securityfailure(void* descriptor);

void report_gsfailure(uint64_t StackCookie)
{
    if (IsProcessorFeaturePresent(0x17))
        __fastfail(2);

    __crtCapturePreviousContext(&GS_ContextRecord);

    GS_ContextRecord_Rip = (uint64_t)_ReturnAddress();
    GS_ContextRecord_Rsp = (uint64_t)((char*)_AddressOfReturnAddress() + 8);
    GS_ExceptionRecord_ExceptionAddress = GS_ContextRecord_Rip;
    GS_ContextRecord_Rcx = StackCookie;

    GS_ExceptionRecord = 0xC0000409;
    GS_ExceptionRecord_ExceptionFlags = 1;
    GS_ExceptionRecord_NumberParameters = 1;
    GS_ExceptionRecord_ExceptionInformation_0[0] = 2;

    uint64_t cookie[2];
    cookie[0] = __security_cookie;
    cookie[1] = security_cookie_complement;

    raise_securityfailure(&GS_ExceptionPointers);
}
