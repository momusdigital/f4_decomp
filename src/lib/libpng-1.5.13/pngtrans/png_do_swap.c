/* libpng 1.5.13, pngtrans.c: png_do_swap, the library's own text, unchanged. The declarations before it are copied
 * from the library's pngconf.h, png.h and pngdebug.h, with the game's build configuration applied. */
#include <string.h>

// src: libpng 1.5.13 pngconf.h
#define FAR
typedef unsigned int png_uint_32;
typedef unsigned char png_byte;
typedef size_t png_size_t;
typedef png_byte                  FAR * png_bytep;

// src: libpng 1.5.13 png.h
typedef struct png_row_info_struct
{
   png_uint_32 width;    /* width of row */
   png_size_t rowbytes;  /* number of bytes in row */
   png_byte color_type;  /* color type of row */
   png_byte bit_depth;   /* bit depth of row */
   png_byte channels;    /* number of channels (1, 2, 3, or 4) */
   png_byte pixel_depth; /* bits per pixel (depth * channels) */
} png_row_info;

typedef png_row_info FAR * png_row_infop;

// src: libpng 1.5.13 pngdebug.h
#  define png_debug(l, m) ((void)0)

// src: f4decomp symbol map
/* Swaps byte order on 16 bit depth images */
void /* PRIVATE */
png_do_swap(png_row_infop row_info, png_bytep row)
{
   png_debug(1, "in png_do_swap");

   if (row_info->bit_depth == 16)
   {
      png_bytep rp = row;
      png_uint_32 i;
      png_uint_32 istop= row_info->width * row_info->channels;

      for (i = 0; i < istop; i++, rp += 2)
      {
         png_byte t = *rp;
         *rp = *(rp + 1);
         *(rp + 1) = t;
      }
   }
}
