// src: libpng 1.5.13 pngwutil.c (stock), png_write_sig
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
  char pad158[0x210-0x158];
  png_uint_32 chunk_name;
  char pad214[0x275-0x214];
  png_byte sig_bytes;
  char pad276[0x4b0-0x276];
  png_uint_32 io_state;
};

extern void png_write_data(png_structp, png_const_bytep, png_size_t);

void png_write_sig(png_structp png_ptr)
{
   png_byte png_signature[8] = {137, 80, 78, 71, 13, 10, 26, 10};

   png_ptr->io_state = 0x12;

   png_write_data(png_ptr, &png_signature[png_ptr->sig_bytes],
      (png_size_t)(8 - png_ptr->sig_bytes));

   if (png_ptr->sig_bytes < 3)
      png_ptr->mode |= 0x1000;
}
