/* libpng 1.5.13, pngset.c: png_set_cHRM_XYZ, the library's own text, unchanged. The declarations before it are copied from the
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
#     define PNG_FIXED_EXPORT(ordinal, type, name, args) PNG_EXPORT(ordinal, type, name, args);
#    define PNG_CONST const
typedef int png_int_32;
#  define FAR
typedef png_int_32 png_fixed_point;
typedef PNG_CONST char            FAR * png_const_charp;

// src: libpng 1.5.13 png.h
typedef struct png_info_def png_info;
typedef png_info FAR * png_infop;
typedef struct png_struct_def png_struct;
typedef png_struct FAR * png_structp;

PNG_FIXED_EXPORT(233, void, png_set_cHRM_XYZ_fixed, (png_structp png_ptr,
    png_infop info_ptr, png_fixed_point int_red_X, png_fixed_point int_red_Y,
    png_fixed_point int_red_Z, png_fixed_point int_green_X,
    png_fixed_point int_green_Y, png_fixed_point int_green_Z,
    png_fixed_point int_blue_X, png_fixed_point int_blue_Y,
    png_fixed_point int_blue_Z))

// src: libpng 1.5.13 pngpriv.h
#  define PNG_EXTERN extern

// png_fixed (src: libpng 1.5.13 pngpriv.h), declared and called through its placeholder png_fixed: the shared symbol map does not name it
PNG_EXTERN png_fixed_point png_fixed PNGARG((png_structp png_ptr, double fp,
   png_const_charp text));

// src: f4decomp symbol map
void PNGAPI
png_set_cHRM_XYZ(png_structp png_ptr, png_infop info_ptr, double red_X,
    double red_Y, double red_Z, double green_X, double green_Y, double green_Z,
    double blue_X, double blue_Y, double blue_Z)
{
   png_set_cHRM_XYZ_fixed(png_ptr, info_ptr,
      png_fixed(png_ptr, red_X, "cHRM Red X"),
      png_fixed(png_ptr, red_Y, "cHRM Red Y"),
      png_fixed(png_ptr, red_Z, "cHRM Red Z"),
      png_fixed(png_ptr, green_X, "cHRM Red X"),
      png_fixed(png_ptr, green_Y, "cHRM Red Y"),
      png_fixed(png_ptr, green_Z, "cHRM Red Z"),
      png_fixed(png_ptr, blue_X, "cHRM Red X"),
      png_fixed(png_ptr, blue_Y, "cHRM Red Y"),
      png_fixed(png_ptr, blue_Z, "cHRM Red Z"));
}
