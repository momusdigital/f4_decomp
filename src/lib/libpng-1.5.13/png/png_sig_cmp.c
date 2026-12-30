/* libpng 1.5.13, png.c: png_sig_cmp, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stdlib.h>
#include <string.h>

// src: libpng 1.5.13 pngconf.h
#    define PNGCAPI __cdecl
#  define PNGAPI PNGCAPI
#    define PNG_CONST const
typedef unsigned char png_byte;
typedef size_t png_size_t;
#  define FAR
typedef PNG_CONST png_byte        FAR * png_const_bytep;

// src: libpng 1.5.13 pngpriv.h
#    define png_memcmp  memcmp

// src: f4decomp symbol map
/* Checks whether the supplied bytes match the PNG signature.  We allow
 * checking less than the full 8-byte signature so that those apps that
 * already read the first few bytes of a file to determine the file type
 * can simply check the remaining bytes for extra assurance.  Returns
 * an integer less than, equal to, or greater than zero if sig is found,
 * respectively, to be less than, to match, or be greater than the correct
 * PNG signature (this is the same behavior as strcmp, memcmp, etc).
 */
int PNGAPI
png_sig_cmp(png_const_bytep sig, png_size_t start, png_size_t num_to_check)
{
   png_byte png_signature[8] = {137, 80, 78, 71, 13, 10, 26, 10};

   if (num_to_check > 8)
      num_to_check = 8;

   else if (num_to_check < 1)
      return (-1);

   if (start > 7)
      return (-1);

   if (start + num_to_check > 8)
      num_to_check = 8 - start;

   return ((int)(png_memcmp(&sig[start], &png_signature[start], num_to_check)));
}
