// Functions of crt/src/atonexit in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142936acc  VC/crt_bld/self_64_amd64/crt/src/atonexit.c:63
typedef void (__cdecl* _PVFV)(void);

extern "C" __declspec(dllimport) void* __cdecl _calloc_crt(size_t count, size_t size);
extern "C" __declspec(dllimport) void* __stdcall EncodePointer(void* ptr);

extern _PVFV* onexitbegin_2;   // __onexitbegin (encoded)
extern _PVFV* onexitend_2;   // __onexitend (encoded)

// src: reasoned name unknown; kept as the placeholder (the CRT's __atonexitinit: sets up the atexit table)
int atonexitinit()
{
    _PVFV* onexitbegin;

    if (onexitbegin_2 != 0)
        return 0;

    onexitbegin = (_PVFV*)_calloc_crt(32, sizeof(_PVFV));
    onexitend_2 = onexitbegin_2 = (_PVFV*)EncodePointer(onexitbegin);

    if (onexitbegin == 0)
        return 24;

    *onexitbegin = (_PVFV)0;
    return 0;
}
