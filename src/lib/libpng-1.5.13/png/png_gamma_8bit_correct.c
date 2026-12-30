/* libpng 1.5.13, png.c: png_gamma_8bit_correct, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <math.h>

// src: libpng 1.5.13 pnglibconf.h
#define PNG_FLOATING_ARITHMETIC_SUPPORTED

// src: libpng 1.5.13 pngconf.h
typedef int png_int_32;
typedef unsigned char png_byte;
typedef png_int_32 png_fixed_point;

// src: f4decomp symbol map
png_byte
png_gamma_8bit_correct(unsigned int value, png_fixed_point gamma_val)
{
   if (value > 0 && value < 255)
   {
#     ifdef PNG_FLOATING_ARITHMETIC_SUPPORTED
         double r = floor(255*pow(value/255.,gamma_val*.00001)+.5);
         return (png_byte)r;
#     else
         png_int_32 lg2 = png_log8bit(value);
         png_fixed_point res;

         if (png_muldiv(&res, gamma_val, lg2, PNG_FP_1))
            return png_exp8bit(res);

         /* Overflow. */
         value = 0;
#     endif
   }

   return (png_byte)value;
}
