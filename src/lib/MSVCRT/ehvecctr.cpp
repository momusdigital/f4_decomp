// Functions of lib/MSVCRT/ehvecctr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937244
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector constructor iterator, __ehvec_ctor)
void __stdcall eh_vector_constructor_iterator(void* ptr, size_t size, int count, void (__stdcall* pCtor)(void*), void (__stdcall* pDtor)(void*))
{
    int i;
    int success = 0;

    __try
    {
        for (i = 0; i < count; i++)
        {
            (*pCtor)(ptr);
            ptr = (char*)ptr + size;
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(ptr, size, i, pDtor);
    }
}
