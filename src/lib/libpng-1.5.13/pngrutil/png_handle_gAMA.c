// src: libpng 1.5.13 pngrutil.c (stock), png_handle_gAMA
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef int png_fixed_point;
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
  char pad158[0x15c];
  png_fixed_point gamma;
};

struct png_info_def {
  char pad0[8];
  png_uint_32 valid;
};

typedef char png_warning_parameters[8][32];

extern void png_error(png_structp, const char *);
extern void png_warning(png_structp, const char *);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern void png_warning_parameter_signed(png_warning_parameters, int, int, png_int_32);
extern void png_formatted_warning(png_structp, png_warning_parameters, const char *);
extern void png_set_gAMA_fixed(png_structp, png_infop, png_fixed_point);


#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_PLTE 0x02
#define PNG_HAVE_IDAT 0x04
#define PNG_INFO_gAMA 0x0001
#define PNG_INFO_sRGB 0x0800
#define PNG_NUMBER_FORMAT_fixed 5

#define png_get_uint_32(buf) (((png_uint_32)(*(buf)) << 24) + ((png_uint_32)(*((buf) + 1)) << 16) + ((png_uint_32)(*((buf) + 2)) << 8) + ((png_uint_32)(*((buf) + 3))))

void png_handle_gAMA(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   png_fixed_point igamma;
   png_byte buf[4];

   if (!(png_ptr->mode & PNG_HAVE_IHDR))
   {
      png_error(png_ptr, "Missing IHDR before gAMA");
      __assume(0);
   }

   else if (png_ptr->mode & PNG_HAVE_IDAT)
   {
      png_warning(png_ptr, "Invalid gAMA after IDAT");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (png_ptr->mode & PNG_HAVE_PLTE)
      png_warning(png_ptr, "Out of place gAMA chunk");

   if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_gAMA)
       && !(info_ptr->valid & PNG_INFO_sRGB))
   {
      png_warning(png_ptr, "Duplicate gAMA chunk");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (length != 4)
   {
      png_warning(png_ptr, "Incorrect gAMA chunk length");
      png_crc_finish(png_ptr, length);
      return;
   }

   png_read_data(png_ptr, buf, 4);
   png_calculate_crc(png_ptr, buf, 4);

   if (png_crc_finish(png_ptr, 0))
      return;

   {
      png_uint_32 uval = png_get_uint_32(buf);
      if (uval > 0x7fffffff)
         uval = 0;
      igamma = (png_fixed_point)uval;
   }

   if (igamma <= 0)
   {
      png_warning(png_ptr, "Ignoring gAMA chunk with out of range gamma");
      return;
   }

   if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_sRGB))
   {
      if (igamma < 45000 || igamma > 46000)
      {
         png_warning_parameters p;
         png_warning_parameter_signed(p, 1, PNG_NUMBER_FORMAT_fixed, igamma);
         png_formatted_warning(png_ptr, p,
             "Ignoring incorrect gAMA value @1 when sRGB is also present");
         return;
      }
   }

   png_ptr->gamma = igamma;
   png_set_gAMA_fixed(png_ptr, info_ptr, igamma);
}
