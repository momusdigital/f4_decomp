// Functions of bnet/ModuleDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <vector>
#include <xutility>

// @f4 0x1425f3040
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* module);

struct LoadedModule {
    void* handle;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(LoadedModule* module);  // the matching release function

// bnet_ModuleDeleter_operator_call: unloads a loaded module and releases its record.  src: reasoned name (placeholder kept)
void bnet_ModuleDeleter_operator_call(void* unused, LoadedModule* module)
{
    if (module) {
        FreeLibrary(module->handle);
        bnet_impl_detail_ToValue_ctor_helper(module);
    }
}
