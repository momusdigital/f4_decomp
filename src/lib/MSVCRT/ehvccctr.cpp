// Functions of lib/MSVCRT/ehvccctr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937b90
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector copy constructor iterator, __ehvec_copy_ctor)
void __stdcall eh_vector_copy_constructor_iterator(void* dst, void* src, size_t size, int count, void (__stdcall* pCopyCtor)(void*, void*), void (__stdcall* pDtor)(void*))
{
    int i;
    int success = 0;

    __try
    {
        for (i = 0; i < count; i++)
        {
            (*pCopyCtor)(dst, src);
            dst = (char*)dst + size;
            src = (char*)src + size;
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(dst, size, i, pDtor);
    }
}
