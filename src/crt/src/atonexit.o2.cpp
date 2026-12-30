// Functions of crt/src/atonexit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142936b1c  VC/crt_bld/self_64_amd64/crt/src/atonexit.c:127
#pragma push_macro("_EXIT_LOCK1")
// src: PC_PDB_2019 0x142936b1c
// _onexit (CRT/atonexit.c): registers an exit function. An EXE whose table is not set up (-1) hands it to the CRT
// DLL; otherwise it goes into this module's own encoded onexit table under the exit lock.

typedef int (__cdecl* _onexit_t)(void);
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __stdcall DecodePointer(void* Ptr);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* Ptr);

extern "C" void __cdecl _lock(int locknum);
extern "C" void __cdecl _unlock(int locknum);
extern "C" _onexit_t __cdecl __dllonexit(_onexit_t func, _PVFV** pbegin, _PVFV** pend);

extern "C" _onexit_t (__cdecl* __imp__onexit)(_onexit_t func);   // the CRT DLL's _onexit

extern "C" _PVFV* onexitbegin_2;   // __onexitbegin (encoded)
extern "C" _PVFV* onexitend_2;   // __onexitend (encoded)

#define _EXIT_LOCK1 8

extern "C" _onexit_t __cdecl _onexit(_onexit_t func)
{
    _PVFV* onexitbegin;
    _PVFV* onexitend;
    _onexit_t retval;

    onexitbegin = (_PVFV*)DecodePointer(onexitbegin_2);

    if (onexitbegin == (_PVFV*)-1)
    {
        /* EXE */
        return __imp__onexit(func);
    }

    _lock(_EXIT_LOCK1);

    __try
    {
        onexitbegin = (_PVFV*)DecodePointer(onexitbegin_2);
        onexitend = (_PVFV*)DecodePointer(onexitend_2);

        retval = __dllonexit((_onexit_t)EncodePointer(func), &onexitbegin, &onexitend);

        onexitbegin_2 = (_PVFV*)EncodePointer(onexitbegin);
        onexitend_2 = (_PVFV*)EncodePointer(onexitend);
    }
    __finally
    {
        _unlock(_EXIT_LOCK1);
    }

    return retval;
}
#pragma pop_macro("_EXIT_LOCK1")
