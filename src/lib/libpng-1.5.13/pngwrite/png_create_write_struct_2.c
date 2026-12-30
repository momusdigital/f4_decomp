#include "f4_common.h"
#include <setjmp.h>

// src: PDB 1.10.155 - libpng 1.5.13 png_create_write_struct_2

extern unsigned char longjmp_2;

struct png_struct_def
{
    unsigned char pad00[0x1b8];
    void *zbuf;              /* 0x1b8 */
    unsigned int zbuf_size;  /* 0x1c0 */
    unsigned char pad1c4[0x2a8];
    int user_width_max;      /* 0x46c */
    int user_height_max;     /* 0x470 */
};
typedef struct png_struct_def *png_structp;

void *png_create_struct_2(int type, void *(*malloc_fn)(void *, size_t), void *mem_ptr);
void png_destroy_struct_2(void *ptr, void (*free_fn)(void *, size_t), void *mem_ptr);
void *png_set_longjmp_fn(void *png_ptr, void *longjmp_fn, size_t jmpbuf_size);
void png_set_mem_fn(void *png_ptr, void *mem_ptr, void *malloc_fn, void *free_fn);
void png_set_error_fn(void *png_ptr, void *error_ptr, void *error_fn, void *warn_fn);
int png_user_version_check(void *png_ptr, const char *user_png_ver);
void *png_malloc_warn(void *png_ptr, size_t size);
void png_free(void *png_ptr, void *ptr);
void png_set_write_fn(void *png_ptr, void *io_ptr, void *write_fn, void *flush_fn);
void png_reset_filter_heuristics(void *png_ptr);
__declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int code);

png_structp png_create_write_struct_2(const char *user_png_ver, void *error_ptr,
    void *error_fn, void *warn_fn, void *mem_ptr,
    void *(*malloc_fn)(void *, size_t), void (*free_fn)(void *, size_t))
{
    // libpng 1.5.13 pngwrite.c:468 (PNG_SETJMP_SUPPORTED, png.h:909)
    volatile int cleanup_needed = 0;
    // libpng 1.5.13 pngwrite.c:471 (png.h:909)
    volatile png_structp png_ptr;

    png_ptr = (png_structp)png_create_struct_2(1, malloc_fn, mem_ptr);
    if (png_ptr == NULL)
        return NULL;

    png_ptr->user_width_max = 0x7fffffff;
    png_ptr->user_height_max = 0x7fffffff;

    if (setjmp(*(jmp_buf *)png_set_longjmp_fn(png_ptr, (void *)&longjmp_2, 0x100)))
        ExitProcess(0);

    png_set_mem_fn(png_ptr, mem_ptr, malloc_fn, free_fn);
    png_set_error_fn(png_ptr, error_ptr, error_fn, warn_fn);

    if (!png_user_version_check(png_ptr, user_png_ver))
        cleanup_needed = 1;

    png_ptr->zbuf_size = 0x2000;

    if (!cleanup_needed)
    {
        png_ptr->zbuf = png_malloc_warn(png_ptr, png_ptr->zbuf_size);
        if (png_ptr->zbuf == NULL)
            cleanup_needed = 1;
    }

    if (cleanup_needed)
    {
        png_free(png_ptr, png_ptr->zbuf);
        png_ptr->zbuf = NULL;
        png_destroy_struct_2(png_ptr, free_fn, mem_ptr);
        return NULL;
    }

    png_set_write_fn(png_ptr, NULL, NULL, NULL);
    png_reset_filter_heuristics(png_ptr);

    return png_ptr;
}
