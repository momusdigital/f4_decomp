// libpng links the static C runtime stream functions.
#define _CRTIMP
#include "f4_common.h"
#include <stdio.h>
#include <intrin.h>

struct png_struct {
    uint8_t pad000[0x130];
    void* io_ptr;
};

// png_error: reports the message and does not return.
void png_error(png_struct* png_ptr, const char* error_message);

// png_default_write_data: writes through the stdio FILE kept in io_ptr.
void png_default_write_data(png_struct* png_ptr, unsigned char* data, size_t length) {
    if (png_ptr == 0) {
        return;
    }
    size_t check = fwrite(data, 1, length, static_cast<FILE*>(png_ptr->io_ptr));
    if (check != length) {
        png_error(png_ptr, "Write Error");
        __debugbreak();
    }
}

