// Functions of crt/eh/amd64/gshandlereh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>
#include "types/_EXCEPTION_RECORD.h"

// @f4 0x142937714  VC/crt_bld/self_64_amd64/crt/prebuild/eh/amd64/gshandlereh.c:66

class _IMAGE_RUNTIME_FUNCTION_ENTRY;
class _CONTEXT;
struct _DISPATCHER_CONTEXT
{
    uint64_t ControlPc;
    uint64_t ImageBase;
    _IMAGE_RUNTIME_FUNCTION_ENTRY* FunctionEntry;
    uint64_t EstablisherFrame;
    uint64_t TargetIp;
    _CONTEXT* ContextRecord;
    void* LanguageHandler;
    void* HandlerData;
};

struct GS_HANDLER_DATA_142937714;

enum EXCEPTION_DISPOSITION_142937714
{
    ExceptionContinueExecution_142937714 = 0,
    ExceptionContinueSearch_142937714 = 1
};

extern "C" void __GSHandlerCheckCommon(void* EstablisherFrame, _DISPATCHER_CONTEXT* DispatcherContext, GS_HANDLER_DATA_142937714* GSHandlerData);
extern "C" EXCEPTION_DISPOSITION_142937714 __CxxFrameHandler3(_EXCEPTION_RECORD* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, _DISPATCHER_CONTEXT* DispatcherContext);

// src: PC_PDB_2019 0x142937714 (the CRT's GS-checking frame handler for functions with C++ exception handling)
extern "C" EXCEPTION_DISPOSITION_142937714 __GSHandlerCheck_EH(_EXCEPTION_RECORD* ExceptionRecord, void* EstablisherFrame, _CONTEXT* ContextRecord, _DISPATCHER_CONTEXT* DispatcherContext)
{
    GS_HANDLER_DATA_142937714* GSHandlerData;
    uint32_t GSUnwindInfo;
    EXCEPTION_DISPOSITION_142937714 Disposition;

    GSHandlerData = (GS_HANDLER_DATA_142937714*)((uint32_t*)DispatcherContext->HandlerData + 1);

    __GSHandlerCheckCommon(EstablisherFrame, DispatcherContext, GSHandlerData);

    GSUnwindInfo = *(uint32_t*)GSHandlerData;
    if (((ExceptionRecord->ExceptionFlags & 0x66) == 0)
            ? (GSUnwindInfo & 1)
            : (GSUnwindInfo & 2))
    {
        Disposition = __CxxFrameHandler3(ExceptionRecord, EstablisherFrame, ContextRecord, DispatcherContext);
    }
    else
    {
        Disposition = ExceptionContinueSearch_142937714;
    }
    return Disposition;
}
