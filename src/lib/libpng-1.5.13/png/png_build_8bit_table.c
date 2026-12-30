/* libpng 1.5.13, png.c: png_build_8bit_table, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stdlib.h>
#include <math.h>

// src: libpng 1.5.13 pngpriv.h
#     define PNG_IMPEXP

// src: libpng 1.5.13 pnglibconf.h
#define PNG_GAMMA_THRESHOLD_FIXED 5000
#define PNG_FLOATING_ARITHMETIC_SUPPORTED

// src: libpng 1.5.13 pngconf.h
#      define PNGARG(arglist) arglist
#    define PNGCAPI __cdecl
#  define PNGAPI PNGCAPI
#  define PNG_FUNCTION(type, name, args, attributes) attributes type name args
#  define PNG_EXPORT_TYPE(type) PNG_IMPEXP type
#  define PNG_EXPORTA(ordinal, type, name, args, attributes) PNG_FUNCTION(PNG_EXPORT_TYPE(type),(PNGAPI name),PNGARG(args), extern attributes)
#        define PNG_ALLOCATED __declspec(restrict)
#    define PNG_CONST const
typedef int png_int_32;
typedef unsigned char png_byte;
typedef size_t png_size_t;
#  define FAR
typedef png_int_32 png_fixed_point;
typedef void                      FAR * png_voidp;
typedef png_byte                  FAR * png_bytep;
typedef png_byte        FAR * FAR * png_bytepp;
       typedef png_size_t    png_alloc_size_t;

// src: libpng 1.5.13 png.h
#define PNG_FP_1    100000
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

PNG_EXPORTA(94, png_voidp, png_malloc,
    (png_structp png_ptr, png_alloc_size_t size),
    PNG_ALLOCATED);

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern
PNG_EXTERN int png_gamma_significant PNGARG((png_fixed_point gamma_value));

PNG_EXTERN png_byte png_gamma_8bit_correct PNGARG((unsigned int value,
    png_fixed_point gamma_value));

// src: libpng 1.5.13 png.c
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

// src: libpng 1.5.13 png.c
/* This is the shared test on whether a gamma value is 'significant' - whether
 * it is worth doing gamma correction.
 */
int /* PRIVATE */
png_gamma_significant(png_fixed_point gamma_val)
{
   return gamma_val < PNG_FP_1 - PNG_GAMMA_THRESHOLD_FIXED ||
       gamma_val > PNG_FP_1 + PNG_GAMMA_THRESHOLD_FIXED;
}

// src: f4decomp symbol map
/* libpng declares this function static (file-local); it is written here with external linkage, because the checker cannot see a static function that nothing in this file calls. */
/* Build a single 8-bit table: same as the 16-bit case but much simpler (and
 * typically much faster).  Note that libpng currently does no sBIT processing
 * (apparently contrary to the spec) so a 256-entry table is always generated.
 */
void
png_build_8bit_table(png_structp png_ptr, png_bytepp ptable,
   PNG_CONST png_fixed_point gamma_val)
{
   unsigned int i;
   png_bytep table = *ptable = (png_bytep)png_malloc(png_ptr, 256);

   if (png_gamma_significant(gamma_val)) for (i=0; i<256; i++)
      table[i] = png_gamma_8bit_correct(i, gamma_val);

   else for (i=0; i<256; ++i)
      table[i] = (png_byte)i;
}
