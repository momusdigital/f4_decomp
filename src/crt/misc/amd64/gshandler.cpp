// Functions of crt/misc/amd64/gshandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x1429376b0  VC/crt_bld/self_64_amd64/crt/prebuild/misc/amd64/gshandler.c:129
struct _IMAGE_RUNTIME_FUNCTION_ENTRY
{
    uint32_t BeginAddress;
    uint32_t EndAddress;
    uint32_t UnwindData;
};

struct _DISPATCHER_CONTEXT
{
    uint64_t ControlPc;
    uint64_t ImageBase;
    _IMAGE_RUNTIME_FUNCTION_ENTRY* FunctionEntry;
};

struct UNWIND_INFO_1429376b0
{
    uint8_t Version : 3;
    uint8_t Flags : 5;
    uint8_t SizeOfProlog;
    uint8_t CountOfCodes;
    uint8_t FrameRegister : 4;
    uint8_t FrameOffset : 4;
};

struct _GS_HANDLER_DATA
{
    union
    {
        struct
        {
            uint32_t EHandler : 1;
            uint32_t UHandler : 1;
            uint32_t HasAlignment : 1;
        } Bits;
        int32_t CookieOffset;
    } u;
    int32_t AlignedBaseOffset;
    int32_t Alignment;
};

extern "C" void __security_check_cookie(uintptr_t cookie);

// src: PC_PDB_2019 0x1429376b0 (the CRT's GS cookie check for exception and unwind handlers)
extern "C" void __GSHandlerCheckCommon(void* EstablisherFrame, _DISPATCHER_CONTEXT* DispatcherContext, _GS_HANDLER_DATA* GSHandlerData)
{
    char* CookieFrameBase;
    uintptr_t Cookie;
    UNWIND_INFO_1429376b0* UnwindInfo;
    uint32_t CookieOffset;

    CookieFrameBase = (char*)EstablisherFrame;
    CookieOffset = GSHandlerData->u.CookieOffset & ~0x07;
    if (GSHandlerData->u.Bits.HasAlignment)
    {
        CookieFrameBase = (char*)((uintptr_t)((char*)EstablisherFrame + GSHandlerData->AlignedBaseOffset) & -GSHandlerData->Alignment);
    }

    Cookie = *(uintptr_t*)(CookieFrameBase + (int32_t)CookieOffset);

    UnwindInfo = (UNWIND_INFO_1429376b0*)(DispatcherContext->FunctionEntry->UnwindData + DispatcherContext->ImageBase);
    char* CookieXorValue = (char*)EstablisherFrame;
    if (UnwindInfo->FrameRegister != 0)
    {
        CookieXorValue += UnwindInfo->FrameOffset * 16;
    }

    Cookie ^= (uintptr_t)CookieXorValue;
    __security_check_cookie(Cookie);
}
