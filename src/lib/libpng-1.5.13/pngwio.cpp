// Functions of lib/libpng-1.5.13/pngwio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424654c0
namespace ns_png_write_data {
// The writer object with its write-function slot.  src: reasoned name
struct Object
{
    uint8_t pad000[0x120];
    void  (*field120)(Object* self);   // +0x120
};

// Reports a fatal writer error.  src: reasoned name
extern "C" __declspec(noreturn) void png_error(Object* self, const char* message);

// Calls the object's write function, or reports a missing one.  src: reasoned name
void png_write_data(Object* self)
{
    void (*fn)(Object*) = self->field120;
    if (fn != NULL)
        fn(self);
    else
        png_error(self, "Call to NULL write function");
}
}   // namespace ns_png_write_data

// @f4 0x142465540
namespace ns_png_flush {
struct Tag {};

struct Object {
    uint8_t pad[0x2a0];
    void (*func)();
};

void png_flush(Object* obj, Tag)
{
    if (obj->func != 0)
    {
        obj->func();
    }
}
}   // namespace ns_png_flush

// @f4 0x142465560
namespace ns_png_default_flush {
// The object holding the stream.  src: reasoned name
struct Object
{
    uint8_t pad000[0x130];
    void*   field130;   // +0x130
};

// An unused by-value argument carried by the wrapper.  src: reasoned name
struct Arg2
{
    uint8_t a;   // +0x00
};

// The C runtime flush.  src: symbol
extern "C" int fflush(void* stream);

// Flushes the object's stream.  src: reasoned name
void png_default_flush(Object* self, Arg2 arg2)
{
    if (self == NULL)
        return;
    fflush(self->field130);
}
}   // namespace ns_png_default_flush

// @f4 0x142465580
namespace ns_png_set_write_fn {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142465580 (declaration types; members are read and written at byte offsets)

extern uint8_t png_default_write_data[];
extern uint8_t png_default_flush_address[];
extern uint8_t str_Can_t_set_both_read_data_fn_and_write_da[];
void png_warning(uint8_t*, uint8_t*);

void png_set_write_fn(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        *(uint64_t*)(a0 + 0x130) = a1;
        *(uint64_t*)(a0 + 0x120) = ((a2 != (uint64_t)0) ? a2 : (uint64_t)png_default_write_data);
        t0 = *(uint64_t*)(a0 + 0x128);
        *(uint64_t*)(a0 + 0x2a0) = ((a3 != (uint64_t)0) ? a3 : (uint64_t)png_default_flush_address);
        if ((t0 != (uint64_t)0)) {
            *(uint64_t*)(a0 + 0x128) = (uint64_t)0;
            png_warning(a0, str_Can_t_set_both_read_data_fn_and_write_da);
        }
    }
}
}   // namespace ns_png_set_write_fn
