/* libpng 1.5.13, pngrutil.c: png_get_uint_31, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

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
#    define PNG_CONST const
typedef unsigned int png_uint_32;
typedef unsigned char png_byte;
#  define FAR
typedef PNG_CONST png_byte        FAR * png_const_bytep;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
#define PNG_UINT_31_MAX ((png_uint_32)0x7fffffffL)
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

// png_error (src: libpng 1.5.13 png.h), declared and called through its placeholder png_error: the shared symbol map does not name it
PNG_EXPORTA(102, void, png_error,
    (png_structp png_ptr, png_const_charp error_message),
    PNG_NORETURN);
PNG_EXPORT(201, png_uint_32, png_get_uint_32, (png_const_bytep buf));
#  define png_get_uint_32(buf) (((png_uint_32)(*(buf)) << 24) + ((png_uint_32)(*((buf) + 1)) << 16) + ((png_uint_32)(*((buf) + 2)) << 8) + ((png_uint_32)(*((buf) + 3))))

// src: f4decomp symbol map
png_uint_32 PNGAPI
png_get_uint_31(png_structp png_ptr, png_const_bytep buf)
{
   png_uint_32 uval = png_get_uint_32(buf);

   if (uval > PNG_UINT_31_MAX)
      png_error(png_ptr, "PNG unsigned integer out of range");

   return (uval);
}
