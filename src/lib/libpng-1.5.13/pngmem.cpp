// Functions of lib/libpng-1.5.13/pngmem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142479600
struct Tag {};

void free_2(void*);

void png_free_default(void* apThis, void* apArg1, Tag)
{
    if (apThis != 0 && apArg1 != 0)
    {
        free_2(apArg1);
    }
}

// @f4 0x142479620
void png_set_mem_fn(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x430) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x438) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x440) = arg4;
    }
}

// @f4 0x142479640
struct PngReadState;

void* png_get_mem_ptr(const PngReadState* png)
{
    if (!png)
        return 0;

    const size_t errorContextOffset = 0x430;
    const unsigned char* state = reinterpret_cast<const unsigned char*>(png);
    return *reinterpret_cast<void* const*>(state + errorContextOffset);
}

// @f4 0x142479650
void png_create_struct_2(void*, int, int);

void png_create_struct(void* apArg1)
{
    png_create_struct_2(apArg1, 0, 0);
}
