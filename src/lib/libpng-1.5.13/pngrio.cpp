// Functions of lib/libpng-1.5.13/pngrio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424655e0
namespace ns_png_read_data {
extern "C" __declspec(noreturn) void png_error(void* self, const char* message);

// src: reasoned name
struct Self;

typedef int (*ReadFunc)(Self* self, void* buffer, uint32_t size, uint32_t offset);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap000[0x128];
    ReadFunc m_pReadFunction;  // 0x128
};

// src: reasoned name — calls the installed read function.
int png_read_data(Self* self, void* buffer, uint32_t size, uint32_t offset)
{
    if (!self->m_pReadFunction)
    {
        png_error(self, "Call to NULL read function");
        __debugbreak();
    }

    return self->m_pReadFunction(self, buffer, size, offset);
}
}   // namespace ns_png_read_data

// @f4 0x142465610
namespace ns_png_default_read_data {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130;
};

extern "C" size_t __cdecl fread(void*, size_t, size_t, void*);
void png_error(Object*, const char*);
extern char str_Read_Error[];

void png_default_read_data(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != 0)
    {
        if (fread(apArg2, 1, (size_t)apArg3, apArg1->m130) != (size_t)apArg3)
        {
            png_error(apArg1, str_Read_Error);
            __debugbreak();
        }
    }
}
}   // namespace ns_png_default_read_data

// @f4 0x142465660
uint64_t png_warning(uint64_t, uint64_t);

extern unsigned char png_default_read_data_address[];
extern unsigned char str_Can_t_set_both_read_data_fn_and_write_da[];

void png_set_read_fn(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        *reinterpret_cast<uint64_t*>(arg1 + 0x130) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x128) = (arg3 != 0) ? arg3 : reinterpret_cast<uintptr_t>(png_default_read_data_address);
        if (!(value271 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x120) = 0;
            png_warning(arg1, reinterpret_cast<uintptr_t>(str_Can_t_set_both_read_data_fn_and_write_da));
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x2a0) = 0;
    }
}
