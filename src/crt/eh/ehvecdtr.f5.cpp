// Functions of crt/eh/ehvecdtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x1429372a8
void __stdcall __ArrayUnwind(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*));

// src: reasoned name unknown; kept as the placeholder (the CRT's eh vector destructor iterator, __ehvec_dtor)
void __stdcall eh_vector_destructor_iterator(void* ptr, size_t size, int count, void (__stdcall* pDtor)(void*))
{
    int success = 0;

    ptr = (char*)ptr + size * count;
    __try
    {
        while (--count >= 0)
        {
            ptr = (char*)ptr - size;
            (*pDtor)(ptr);
        }
        success = 1;
    }
    __finally
    {
        if (!success)
            __ArrayUnwind(ptr, size, count, pDtor);
    }
}
