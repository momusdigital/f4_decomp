/* libpng 1.5.13, pngrtran.c: png_set_alpha_mode, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <math.h>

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
#      define PNG_NORETURN __declspec(noreturn)
#     define PNG_FIXED_EXPORT(ordinal, type, name, args) PNG_EXPORT(ordinal, type, name, args);
#    define PNG_CONST const
typedef int png_int_32;
#  define FAR
typedef png_int_32 png_fixed_point;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
#define PNG_FP_1    100000
#define PNG_FP_MAX  ((png_fixed_point)0x7fffffffL)
#define PNG_FP_MIN  (-PNG_FP_MAX)
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

// png_set_alpha_mode_fixed (src: libpng 1.5.13 png.h), declared and called through its placeholder png_set_alpha_mode_fixed: the shared symbol map does not name it
PNG_FIXED_EXPORT(228, void, png_set_alpha_mode_fixed, (png_structp png_ptr,
    int mode, png_fixed_point output_gamma))

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

// png_fixed_error (src: libpng 1.5.13 pngpriv.h), declared and called through its placeholder png_fixed_error: the shared symbol map names it only with a C++ decoration, which a C call cannot bind
PNG_EXTERN PNG_FUNCTION(void, png_fixed_error, (png_structp png_ptr,
   png_const_charp name),PNG_NORETURN);

// src: libpng 1.5.13 pngrtran.c
static png_fixed_point
convert_gamma_value(png_structp png_ptr, double output_gamma)
{
   /* The following silently ignores cases where fixed point (times 100,000)
    * gamma values are passed to the floating point API.  This is safe and it
    * means the fixed point constants work just fine with the floating point
    * API.  The alternative would just lead to undetected errors and spurious
    * bug reports.  Negative values fail inside the _fixed API unless they
    * correspond to the flag values.
    */
   if (output_gamma > 0 && output_gamma < 128)
      output_gamma *= PNG_FP_1;

   /* This preserves -1 and -2 exactly: */
   output_gamma = floor(output_gamma + .5);

   if (output_gamma > PNG_FP_MAX || output_gamma < PNG_FP_MIN)
      png_fixed_error(png_ptr, "gamma value");

   return (png_fixed_point)output_gamma;
}

// png_set_alpha_mode (src: libpng 1.5.13 pngrtran.c): the shared symbol map does not name this function, so it is written under its placeholder png_set_alpha_mode
void PNGAPI
png_set_alpha_mode(png_structp png_ptr, int mode, double output_gamma)
{
   png_set_alpha_mode_fixed(png_ptr, mode, convert_gamma_value(png_ptr,
      output_gamma));
}
