// Functions of lib/libpng-1.5.13/pngmem in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1424794d0
extern "C" void* malloc_2(size_t size);
extern "C" void* memset_2(void* dest, int value, size_t count);

typedef void* (*AllocFn)(void* scratch, size_t size);

// Scratch png_struct passed to the user allocator; the memory pointer sits at 0x430.
struct PngStructDummy
{
    unsigned char unused[0x430];
    void* mem_ptr;
    unsigned char tail[0xa8];
};

void* png_create_struct_2(int type, AllocFn allocator, void* mem_ptr) // src: PDB 1.10.155
{
    size_t size;
    if (type == 2)
        size = 0x138;
    else if (type == 1)
        size = 0x4e0;
    else
        return 0;

    PngStructDummy dummy;
    void* result;
    if (allocator != 0)
    {
        dummy.mem_ptr = mem_ptr;
        result = allocator(&dummy, size);
        if (result != 0)
            memset_2(result, 0, size);
        return result;
    }

    result = malloc_2(size);
    if (result != 0)
        memset_2(result, 0, size);
    return result;
}

// @f4 0x142479570
namespace ns_png_destroy_struct_2 {
// src: libpng 1.5.13 pngmem.c

extern "C" void free(void*);

typedef struct {
    char pad[0x430];
    void* mem_ptr;
    char pad2[0x4e0 - 0x438];
} png_struct;

typedef png_struct* png_structp;
typedef void (*png_free_ptr)(png_structp, void*);

extern "C" void png_destroy_struct_2(void* struct_ptr, png_free_ptr free_fn, void* mem_ptr)
{
    if (struct_ptr != 0)
    {
        if (free_fn != 0)
        {
            png_struct dummy_struct;
            png_structp png_ptr = &dummy_struct;
            png_ptr->mem_ptr = mem_ptr;
            (*(free_fn))(png_ptr, struct_ptr);
            return;
        }
        free(struct_ptr);
    }
}
}   // namespace ns_png_destroy_struct_2
