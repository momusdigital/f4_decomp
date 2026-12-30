/* libpng 1.5.13, pngtrans.c: png_do_packswap, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stdlib.h>

// src: libpng 1.5.13 pngconf.h
#    define PNG_CONST const
typedef unsigned int png_uint_32;
typedef unsigned char png_byte;
typedef size_t png_size_t;
#  define FAR
typedef png_byte                  FAR * png_bytep;
typedef PNG_CONST png_byte        FAR * png_const_bytep;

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

// src: libpng 1.5.13 pngtrans.c
// onebppswaptable (src: libpng 1.5.13 pngtrans.c), a table the library defines static (file-local), declared here extern from its definition's head and read through its placeholder png_onebppswaptable: the shared symbol map does not name it
extern PNG_CONST png_byte png_onebppswaptable[256];
// twobppswaptable (src: libpng 1.5.13 pngtrans.c), a table the library defines static (file-local), declared here extern from its definition's head and read through its placeholder png_twobppswaptable: the shared symbol map does not name it
extern PNG_CONST png_byte png_twobppswaptable[256];
// fourbppswaptable (src: libpng 1.5.13 pngtrans.c), a table the library defines static (file-local), declared here extern from its definition's head and read through its placeholder png_fourbppswaptable: the shared symbol map does not name it
extern PNG_CONST png_byte png_fourbppswaptable[256];

// src: f4decomp symbol map
/* Swaps pixel packing order within bytes */
void /* PRIVATE */
png_do_packswap(png_row_infop row_info, png_bytep row)
{
   png_debug(1, "in png_do_packswap");

   if (row_info->bit_depth < 8)
   {
      png_bytep rp;
      png_const_bytep end, table;

      end = row + row_info->rowbytes;

      if (row_info->bit_depth == 1)
         table = png_onebppswaptable;

      else if (row_info->bit_depth == 2)
         table = png_twobppswaptable;

      else if (row_info->bit_depth == 4)
         table = png_fourbppswaptable;

      else
         return;

      for (rp = row; rp < end; rp++)
         *rp = table[*rp];
   }
}
