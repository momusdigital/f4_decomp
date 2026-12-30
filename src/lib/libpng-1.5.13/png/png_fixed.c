/* libpng 1.5.13, png.c: png_fixed, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <math.h>

// src: libpng 1.5.13 pngconf.h
#  define PNG_FUNCTION(type, name, args, attributes) attributes type name args
#      define PNG_NORETURN __declspec(noreturn)
#    define PNG_CONST const
typedef int png_int_32;
#  define FAR
typedef png_int_32 png_fixed_point;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

// png_fixed_error (src: libpng 1.5.13 pngpriv.h), declared and called through its placeholder png_fixed_error: the shared symbol map names it only with a C++ decoration, which a C call cannot bind
PNG_EXTERN PNG_FUNCTION(void, png_fixed_error, (png_structp png_ptr,
   png_const_charp name),PNG_NORETURN);

// png_fixed (src: libpng 1.5.13 png.c): the shared symbol map does not name this function, so it is written under its placeholder png_fixed
png_fixed_point
png_fixed(png_structp png_ptr, double fp, png_const_charp text)
{
   double r = floor(100000 * fp + .5);

   if (r > 2147483647. || r < -2147483648.)
      png_fixed_error(png_ptr, text);

   return (png_fixed_point)r;
}
