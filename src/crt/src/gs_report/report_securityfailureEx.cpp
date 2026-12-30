// __report_securityfailureEx: the statically linked C runtime's report of a security failure with extra parameters:
// fail fast where the processor supports it, otherwise record where it happened, the failure code and up to 14
// parameters in the runtime's exception record and context and raise it.
#include <intrin.h>

// src: Windows SDK 8.0 winnt.h (the public x64 layouts, written out with only the members this code touches named)
struct _EXCEPTION_RECORD
{
    unsigned long ExceptionCode;
    unsigned long ExceptionFlags;
    struct _EXCEPTION_RECORD* ExceptionRecord;
    void* ExceptionAddress;
    unsigned long NumberParameters;
    unsigned __int64 ExceptionInformation[15];
};

struct _CONTEXT
{
    unsigned char unknown000[0x98];
    unsigned __int64 Rsp;
    unsigned char unknown0A0[0x58];
    unsigned __int64 Rip;
    unsigned char unknown100[0x3D0];
};

struct _EXCEPTION_POINTERS
{
    struct _EXCEPTION_RECORD* ExceptionRecord;
    struct _CONTEXT* ContextRecord;
};

// src: f4decomp symbol map (kernel32's IsProcessorFeaturePresent; this runtime object calls it directly, not through
// the import table)
int __stdcall IsProcessorFeaturePresent(unsigned long ProcessorFeature);
// src: f4decomp symbol map
void __cdecl __crtCaptureCurrentContext(struct _CONTEXT* pContextRecord);
// src: f4decomp symbol map
void __cdecl __raise_securityfailure(struct _EXCEPTION_POINTERS* exceptionPointers);

// The runtime's own exception record, context record and the pair of pointers to them (file-static in the runtime,
// not named by the shared symbol map).
extern struct _EXCEPTION_RECORD GS_ExceptionRecord;
extern struct _CONTEXT GS_ContextRecord;
extern struct _EXCEPTION_POINTERS GS_ExceptionPointers;

// src: PC_PDB_2019 0x142937540
void __cdecl __report_securityfailureEx(unsigned long FailureCode, unsigned long NumberParameters, void** Parameters)
{
    unsigned long i;

    if (IsProcessorFeaturePresent(23))   // PF_FASTFAIL_AVAILABLE
        __fastfail(FailureCode);

    __crtCaptureCurrentContext(&GS_ContextRecord);
    GS_ContextRecord.Rip = (unsigned __int64)_ReturnAddress();
    GS_ContextRecord.Rsp = (unsigned __int64)_AddressOfReturnAddress() + 8;

    GS_ExceptionRecord.ExceptionAddress = GS_ContextRecord.Rip;
    GS_ExceptionRecord.ExceptionCode = 0xC0000409;   // STATUS_STACK_BUFFER_OVERRUN
    GS_ExceptionRecord.ExceptionFlags = 1;           // EXCEPTION_NONCONTINUABLE

    // no parameter array: no parameters; at most 14 of them fit beside the failure code
    if (NumberParameters > 0 && Parameters == 0)
        NumberParameters = 0;
    if (NumberParameters > 14)
        NumberParameters--;

    GS_ExceptionRecord.NumberParameters = NumberParameters + 1;
    GS_ExceptionRecord.ExceptionInformation[0] = FailureCode;
    for (i = 0; i < NumberParameters; i++)
        GS_ExceptionRecord.ExceptionInformation[i + 1] = (unsigned __int64)Parameters[i];

    __raise_securityfailure(&GS_ExceptionPointers);
}
