// Functions of crt/misc/amd64/gshandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937690  VC/crt_bld/self_64_amd64/crt/prebuild/misc/amd64/gshandler.c:78
struct Record {
    char pad00[0x38];
    void* extra;  // 38
};
void GSHandlerCheckCommon(void* b, Record* record, void* extra);

// Runs GSHandlerCheckCommon for the record and answers 1.
uint32_t GSHandlerCheck(void* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, Record* DispatcherContext)
{
    GSHandlerCheckCommon(EstablisherFrame, DispatcherContext, DispatcherContext->extra);
    return 1;
}
