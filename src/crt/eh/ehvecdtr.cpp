// Functions of crt/eh/ehvecdtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937308  VC/crt_bld/self_64_amd64/crt/prebuild/eh/ehvecdtr.cpp:89
__declspec(noreturn) void terminate();

int ArrayUnwindFilter_ehvecdtr(void** pExPtrs)
{
    uint32_t code = *(uint32_t*)(*pExPtrs);
    if (code == 0xe06d7363)
    {
        terminate();
    }
    return 0;
}

// @f4 0x142937324  VC/crt_bld/self_64_amd64/crt/prebuild/eh/ehvecdtr.cpp:112
static int ArrayUnwindFilter(void* pExPtrs)
{
    if (pExPtrs) {
        std::terminate();
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// src: PC_PDB_2019 0x142937324
void __ArrayUnwind(void* ptr, unsigned __int64 size, int count, void (*pDtor)(void*))
{
    __try {
        while (--count >= 0) {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
    } __except (ArrayUnwindFilter(GetExceptionInformation())) {
    }
}
