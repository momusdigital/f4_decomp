// src: libpng 1.5.13 pngrutil.c (stock), png_handle_sRGB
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
  char pad158[0x2c8];
  png_byte is_sRGB;
  char pad421[1];
  png_byte rgb_to_gray_coefficients_set;
  unsigned short rgb_to_gray_red_coeff;
  unsigned short rgb_to_gray_green_coeff;
};

struct png_info_def {
  char pad0[8];
  png_uint_32 valid;
  char pad_c[0x28];
  png_fixed_point gamma;
  char pad38[0x68];
  png_fixed_point x_white, y_white, x_red, y_red, x_green, y_green, x_blue, y_blue;
};

typedef char png_warning_parameters[8][32];

extern void png_error(png_structp, const char *);
extern void png_warning(png_structp, const char *);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern void png_warning_parameter_signed(png_warning_parameters, int, int, png_int_32);
extern void png_formatted_warning(png_structp, png_warning_parameters, const char *);
extern void png_set_sRGB_gAMA_and_cHRM(png_structp, png_infop, int);


#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_PLTE 0x02
#define PNG_HAVE_IDAT 0x04
#define PNG_INFO_gAMA 0x0001
#define PNG_INFO_cHRM 0x0004
#define PNG_INFO_sRGB 0x0800
#define PNG_sRGB_INTENT_LAST 4
#define PNG_NUMBER_FORMAT_fixed 5

void png_handle_sRGB(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   int intent;
   png_byte buf[1];

   if (!(png_ptr->mode & PNG_HAVE_IHDR))
   {
      png_error(png_ptr, "Missing IHDR before sRGB");
      __assume(0);
   }

   else if (png_ptr->mode & PNG_HAVE_IDAT)
   {
      png_warning(png_ptr, "Invalid sRGB after IDAT");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (png_ptr->mode & PNG_HAVE_PLTE)
      png_warning(png_ptr, "Out of place sRGB chunk");

   if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_sRGB))
   {
      png_warning(png_ptr, "Duplicate sRGB chunk");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (length != 1)
   {
      png_warning(png_ptr, "Incorrect sRGB chunk length");
      png_crc_finish(png_ptr, length);
      return;
   }

   png_read_data(png_ptr, buf, 1);
   png_calculate_crc(png_ptr, buf, 1);

   if (png_crc_finish(png_ptr, 0))
      return;

   intent = buf[0];

   if (intent >= PNG_sRGB_INTENT_LAST)
   {
      png_warning(png_ptr, "Unknown sRGB intent");
      return;
   }

   if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_gAMA))
   {
      if (info_ptr->gamma < 45000 || info_ptr->gamma > 46000)
      {
         png_warning_parameters p;

         png_warning_parameter_signed(p, 1, PNG_NUMBER_FORMAT_fixed,
            info_ptr->gamma);

         png_formatted_warning(png_ptr, p,
             "Ignoring incorrect gAMA value @1 when sRGB is also present");
      }
   }

   if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_cHRM))
      if (info_ptr->x_white < 30270 || info_ptr->x_white > 32270 ||
          info_ptr->y_white < 31900 || info_ptr->y_white > 33900 ||
          info_ptr->x_red   < 63000 || info_ptr->x_red   > 65000 ||
          info_ptr->y_red   < 32000 || info_ptr->y_red   > 34000 ||
          info_ptr->x_green < 29000 || info_ptr->x_green > 31000 ||
          info_ptr->y_green < 59000 || info_ptr->y_green > 61000 ||
          info_ptr->x_blue  < 14000 || info_ptr->x_blue  > 16000 ||
          info_ptr->y_blue  <  5000 || info_ptr->y_blue  >  7000)
      {
         png_warning(png_ptr,
             "Ignoring incorrect cHRM value when sRGB is also present");
      }

   png_ptr->is_sRGB = 1;

   if (!png_ptr->rgb_to_gray_coefficients_set)
   {
      png_ptr->rgb_to_gray_red_coeff   =  6968;
      png_ptr->rgb_to_gray_green_coeff = 23434;

      png_ptr->rgb_to_gray_coefficients_set = 1;
   }

   png_set_sRGB_gAMA_and_cHRM(png_ptr, info_ptr, intent);
}
