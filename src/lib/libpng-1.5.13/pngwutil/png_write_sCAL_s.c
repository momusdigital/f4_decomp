/* libpng 1.5.13, pngwutil.c: png_write_sCAL_s, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stdlib.h>
#include <string.h>

// src: Windows SDK 7.1 WinBase.h, WinNT.h (written out with the SDK's macros expanded; <windows.h> is not in the checker's setup)
__declspec(dllimport) int __stdcall lstrlenA(const char *lpString);
#define RtlCopyMemory(Destination,Source,Length) memcpy((Destination),(Source),(Length))
#define CopyMemory RtlCopyMemory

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
typedef unsigned int png_uint_32;
typedef unsigned char png_byte;
typedef size_t png_size_t;
#  define FAR
typedef PNG_CONST png_byte        FAR * png_const_bytep;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

PNG_EXPORT(105, void, png_warning, (png_structp png_ptr,
    png_const_charp warning_message));

// src: libpng 1.5.13 pngpriv.h
#    define png_strlen  lstrlenA
#    define png_memcpy  CopyMemory
#define PNG_32b(b,s) ((png_uint_32)(b) << (s))
#define PNG_CHUNK(b1,b2,b3,b4) (PNG_32b(b1,24) | PNG_32b(b2,16) | PNG_32b(b3,8) | PNG_32b(b4,0))
#define png_sCAL PNG_CHUNK(115,  67,  65,  76)

// src: libpng 1.5.13 pngdebug.h
#  define png_debug(l, m) ((void)0)
#  define png_debug1(l, m, p1) ((void)0)

// src: libpng 1.5.13 pngwutil.c
/* libpng declares png_write_complete_chunk static (file-local); the game calls it out of line, so it is declared here without static, because C cannot declare a static function without its body. */
void
png_write_complete_chunk(png_structp png_ptr, png_uint_32 chunk_name,
   png_const_bytep data, png_size_t length);

// src: f4decomp symbol map
/* Write the sCAL chunk */
void /* PRIVATE */
png_write_sCAL_s(png_structp png_ptr, int unit, png_const_charp width,
    png_const_charp height)
{
   png_byte buf[64];
   png_size_t wlen, hlen, total_len;

   png_debug(1, "in png_write_sCAL_s");

   wlen = png_strlen(width);
   hlen = png_strlen(height);
   total_len = wlen + hlen + 2;

   if (total_len > 64)
   {
      png_warning(png_ptr, "Can't write sCAL (buffer too small)");
      return;
   }

   buf[0] = (png_byte)unit;
   png_memcpy(buf + 1, width, wlen + 1);      /* Append the '\0' here */
   png_memcpy(buf + wlen + 2, height, hlen);  /* Do NOT append the '\0' here */

   png_debug1(3, "sCAL total length = %u", (unsigned int)total_len);
   png_write_complete_chunk(png_ptr, png_sCAL, buf, total_len);
}
