// src: libpng 1.5.13 pngrutil.c (stock), png_handle_oFFs
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef struct png_info_def png_info;
typedef png_info *png_infop;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
};

struct png_info_def {
  char pad0[8];
  png_uint_32 valid;
};

extern void png_error(png_structp, const char *);
extern void png_warning(png_structp, const char *);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern void png_set_oFFs(png_structp, png_infop, png_int_32, png_int_32, int);


#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_IDAT 0x04
#define PNG_INFO_oFFs 0x0100

#define png_get_uint_32(buf) (((png_uint_32)(*(buf)) << 24) + ((png_uint_32)(*((buf) + 1)) << 16) + ((png_uint_32)(*((buf) + 2)) << 8) + ((png_uint_32)(*((buf) + 3))))
#define png_get_int_32(buf) ((png_int_32)((*(buf) & 0x80) ? -((png_int_32)((png_get_uint_32(buf) ^ 0xffffffffL) + 1)) : (png_int_32)png_get_uint_32(buf)))

void png_handle_oFFs(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   png_byte buf[9];
   png_int_32 offset_x, offset_y;
   int unit_type;

   if (!(png_ptr->mode & PNG_HAVE_IHDR))
   {
      png_error(png_ptr, "Missing IHDR before oFFs");
      __assume(0);
   }

   else if (png_ptr->mode & PNG_HAVE_IDAT)
   {
      png_warning(png_ptr, "Invalid oFFs after IDAT");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_oFFs))
   {
      png_warning(png_ptr, "Duplicate oFFs chunk");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (length != 9)
   {
      png_warning(png_ptr, "Incorrect oFFs chunk length");
      png_crc_finish(png_ptr, length);
      return;
   }

   png_read_data(png_ptr, buf, 9);
   png_calculate_crc(png_ptr, buf, 9);

   if (png_crc_finish(png_ptr, 0))
      return;

   offset_x = png_get_int_32(buf);
   offset_y = png_get_int_32(buf + 4);
   unit_type = buf[8];
   png_set_oFFs(png_ptr, info_ptr, offset_x, offset_y, unit_type);
}
