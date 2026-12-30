/* libpng 1.5.13, png.c: png_check_cHRM_fixed, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stdlib.h>

// src: libpng 1.5.13 pngpriv.h
#     define PNG_IMPEXP

// src: libpng 1.5.13 pngconf.h
#      define PNGARG(arglist) arglist
#    define PNGCAPI __cdecl
#  define PNGAPI PNGCAPI
#  define PNG_FUNCTION(type, name, args, attributes) attributes type name args
#  define PNG_EXPORT_TYPE(type) PNG_IMPEXP type
#  define PNG_EXPORTA(ordinal, type, name, args, attributes) PNG_FUNCTION(PNG_EXPORT_TYPE(type),(PNGAPI name),PNGARG(args), extern attributes)
#define PNG_EMPTY /*empty list*/
#define PNG_EXPORT(ordinal, type, name, args) PNG_EXPORTA(ordinal, type, name, args, PNG_EMPTY)
#    define PNG_CONST const
typedef int png_int_32;
#  define FAR
typedef png_int_32 png_fixed_point;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
#define PNG_FP_1    100000
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

PNG_EXPORT(105, void, png_warning, (png_structp png_ptr,
    png_const_charp warning_message));

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

PNG_EXTERN void png_64bit_product PNGARG((long v1, long v2,
    unsigned long *hi_product, unsigned long *lo_product));

// src: libpng 1.5.13 pngdebug.h
#  define png_debug(l, m) ((void)0)

// src: f4decomp symbol map
int /* PRIVATE */
png_check_cHRM_fixed(png_structp png_ptr,
   png_fixed_point white_x, png_fixed_point white_y, png_fixed_point red_x,
   png_fixed_point red_y, png_fixed_point green_x, png_fixed_point green_y,
   png_fixed_point blue_x, png_fixed_point blue_y)
{
   int ret = 1;
   unsigned long xy_hi,xy_lo,yx_hi,yx_lo;

   png_debug(1, "in function png_check_cHRM_fixed");

   if (png_ptr == NULL)
      return 0;

   /* (x,y,z) values are first limited to 0..100000 (PNG_FP_1), the white
    * y must also be greater than 0.  To test for the upper limit calculate
    * (PNG_FP_1-y) - x must be <= to this for z to be >= 0 (and the expression
    * cannot overflow.)  At this point we know x and y are >= 0 and (x+y) is
    * <= PNG_FP_1.  The previous test on PNG_MAX_UINT_31 is removed because it
    * pointless (and it produces compiler warnings!)
    */
   if (white_x < 0 || white_y <= 0 ||
         red_x < 0 ||   red_y <  0 ||
       green_x < 0 || green_y <  0 ||
        blue_x < 0 ||  blue_y <  0)
   {
      png_warning(png_ptr,
        "Ignoring attempt to set negative chromaticity value");
      ret = 0;
   }
   /* And (x+y) must be <= PNG_FP_1 (so z is >= 0) */
   if (white_x > PNG_FP_1 - white_y)
   {
      png_warning(png_ptr, "Invalid cHRM white point");
      ret = 0;
   }

   if (red_x > PNG_FP_1 - red_y)
   {
      png_warning(png_ptr, "Invalid cHRM red point");
      ret = 0;
   }

   if (green_x > PNG_FP_1 - green_y)
   {
      png_warning(png_ptr, "Invalid cHRM green point");
      ret = 0;
   }

   if (blue_x > PNG_FP_1 - blue_y)
   {
      png_warning(png_ptr, "Invalid cHRM blue point");
      ret = 0;
   }

   png_64bit_product(green_x - red_x, blue_y - red_y, &xy_hi, &xy_lo);
   png_64bit_product(green_y - red_y, blue_x - red_x, &yx_hi, &yx_lo);

   if (xy_hi == yx_hi && xy_lo == yx_lo)
   {
      png_warning(png_ptr,
         "Ignoring attempt to set cHRM RGB triangle with zero area");
      ret = 0;
   }

   return ret;
}

// src: libpng 1.5.13 png.c
void /* PRIVATE */
png_64bit_product (long v1, long v2, unsigned long *hi_product,
    unsigned long *lo_product)
{
   int a, b, c, d;
   long lo, hi, x, y;

   a = (v1 >> 16) & 0xffff;
   b = v1 & 0xffff;
   c = (v2 >> 16) & 0xffff;
   d = v2 & 0xffff;

   lo = b * d;                   /* BD */
   x = a * d + c * b;            /* AD + CB */
   y = ((lo >> 16) & 0xffff) + x;

   lo = (lo & 0xffff) | ((y & 0xffff) << 16);
   hi = (y >> 16) & 0xffff;

   hi += a * c;                  /* AC */

   *hi_product = (unsigned long)hi;
   *lo_product = (unsigned long)lo;
}
