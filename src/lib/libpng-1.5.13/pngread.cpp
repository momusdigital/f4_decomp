// Functions of lib/libpng-1.5.13/pngread in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14245c1a0
void png_read_transform_info(void*, void*);
void png_read_start_row(void*);

void png_read_update_info(void* object, void* object2)
{
    if (object != 0) {
        png_read_start_row(object);
        png_read_transform_info(object, object2);
    }
}

// @f4 0x14245c1e0
namespace ns_png_start_read_image {
struct Dummy
{
    int x;
};

void png_read_start_row(void*, Dummy);

void png_start_read_image(void* obj, Dummy d)
{
    if (obj != 0)
    {
        png_read_start_row(obj, d);
    }
}
}   // namespace ns_png_start_read_image
