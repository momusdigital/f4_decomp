// Functions of lib/libpng-1.5.13/pngerror in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245f5a0
#pragma push_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma push_macro("PNG_WARNING_PARAMETER_SIZE")
// src: PDB 1.10.155 (libpng pngerror.c)
#define PNG_WARNING_PARAMETER_SIZE 32
#define PNG_WARNING_PARAMETER_COUNT 8

typedef char png_warning_parameters[PNG_WARNING_PARAMETER_COUNT][PNG_WARNING_PARAMETER_SIZE];

static size_t png_safecat(char* buffer, size_t bufsize, size_t pos, const char* string)
{
    if (buffer != NULL && pos < bufsize) {
        if (string != NULL)
            while (*string != '\0' && pos < bufsize - 1)
                buffer[pos++] = *string++;

        buffer[pos] = '\0';
    }

    return pos;
}

extern "C" void png_warning_parameter(png_warning_parameters p, int number, const char* string)
{
    if (number > 0 && number <= PNG_WARNING_PARAMETER_COUNT)
        (void)png_safecat(p[number - 1], (sizeof p[number - 1]), 0, string);
}
#pragma pop_macro("PNG_WARNING_PARAMETER_COUNT")
#pragma pop_macro("PNG_WARNING_PARAMETER_SIZE")

// @f4 0x14245f830
struct TargetStruct
{
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" TargetStruct* png_set_longjmp_fn(TargetStruct* self, void* val, uint64_t r8)
{
    if (self != nullptr)
    {
        if (r8 == 0x100)
        {
            self->unk100 = val;
            return self;
        }
    }

    return nullptr;
}

// @f4 0x14245f870
extern "C" void* iob_func();
extern "C" int fprintf_2(void* stream, const char* format, ...);
extern "C" char str_empty_12;

extern "C" int png_default_warning(const char* msg)
{
    void* stream = iob_func();
    fprintf_2(static_cast<char*>(stream) + 0x60, "libpng warning: %s", msg);
    void* stream2 = iob_func();
    return fprintf_2(static_cast<char*>(stream2) + 0x60, &str_empty_12);
}

// @f4 0x14245f8b0
void png_set_error_fn(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x118) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = arg3;
        *reinterpret_cast<uint64_t*>(arg1 + 0x110) = arg4;
    }
}

// @f4 0x14245f8d0
struct png_get_error_ptr_Object
{
    uint8_t unk000[0x118];
    void*   data; // 0x118
};

// Reasoned: the object's data, or NULL without an object.
void* png_get_error_ptr(const png_get_error_ptr_Object* object)
{
    if (!object)
        return NULL;
    return object->data;
}

// @f4 0x14245f8e0
namespace ns_png_warning {
extern "C" void* __iob_func(void);
extern "C" int fprintf(void* stream, const char* format, ...);

extern const char str_empty_12[];

struct WarningContext
{
    uint8_t unk00[0x110];
    void (*unk110)(WarningContext*, const char*);
};

void png_warning(WarningContext* context, const char* message)
{
    int offset = 0;
    const char* original = message;

    if (context != 0)
    {
        if (*message == '#')
        {
            offset = 1;
            int index = 1;
            do
            {
                if (message[index] == ' ')
                    break;
                ++index;
                ++offset;
            } while (index < 15);
        }

        if (context->unk110 != 0)
        {
            context->unk110(context, original + offset);
            return;
        }
    }

    const char* adjusted = original + offset;
    fprintf((uint8_t*)__iob_func() + 0x60, "libpng warning: %s", adjusted);
    fprintf((uint8_t*)__iob_func() + 0x60, str_empty_12);
}
}   // namespace ns_png_warning

// @f4 0x14245fbd0
namespace ns_png_default_error {
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int exitCode);

// Statically linked CRT entry points (direct calls in the game).
struct FILE { char data[0x30]; };
extern "C" FILE* __cdecl __iob_func(void);
extern "C" int __cdecl fprintf(FILE* stream, const char* format, ...);


struct png_struct
{
    char pad00[0x100];
    void (*longjmp_fn)(png_struct*, int);   // 0x100
};

extern const char str_libpng_error_s[];   // libpng error format string (the literal does not bind by content)
void png_default_error(png_struct* png_ptr, const char* error_message)
{
    fprintf(&__iob_func()[2], str_libpng_error_s, error_message ? error_message : "undefined");
    fprintf(&__iob_func()[2], "\n");
    if (png_ptr && png_ptr->longjmp_fn)
        png_ptr->longjmp_fn(png_ptr, 1);
    ExitProcess(0);
}
}   // namespace ns_png_default_error

// @f4 0x14245fcd0
namespace ns_png_benign_error {
struct Object {
    uint8_t pad0[0x158];
    uint32_t flags;
};

void png_warning(Object*);
__declspec(noreturn) void png_error(Object*);

void png_benign_error_2(Object* obj)
{
    if ((obj->flags & 0x800000) != 0)
    {
        png_warning(obj);
    }
    else
    {
        png_error(obj);
    }
}
}   // namespace ns_png_benign_error

// @f4 0x14245fd30
struct png_chunk_benign_error_2_Object;
void png_chunk_warning(png_chunk_benign_error_2_Object* object);
__declspec(noreturn) void png_chunk_error();

// Reasoned: proceeds when flag 0x800000 (0x158) is set; otherwise a fatal error.
struct png_chunk_benign_error_2_Object
{
    void png_chunk_benign_error_2();

    uint8_t  unk00[0x158];
    uint32_t flags; // 0x158
};

void png_chunk_benign_error_2_Object::png_chunk_benign_error_2()
{
    if (flags & 0x800000)
        png_chunk_warning(this);
    else
        png_chunk_error();
}
