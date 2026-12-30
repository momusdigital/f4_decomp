// src: libpng 1.5.13 pngrutil.c (stock), png_handle_tRNS
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned short png_uint_16;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef struct png_info_def png_info;
typedef png_info *png_infop;

typedef struct png_color_16_struct {
  png_byte index;
  png_uint_16 red;
  png_uint_16 green;
  png_uint_16 blue;
  png_uint_16 gray;
} png_color_16;
typedef png_color_16 *png_color_16p;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
  char pad158[0x260-0x158];
  png_uint_16 num_palette;
  char pad262[0x268-0x262];
  png_uint_16 num_trans;
  char pad26a[0x26f-0x26a];
  png_byte color_type;
  char pad270[0x308-0x270];
  png_color_16 trans_color;
};

struct png_info_def {
  char pad0[8];
  png_uint_32 valid;
};

extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_warning(png_structp, const char *);
extern void png_error(png_structp, const char *);
extern void png_set_tRNS(png_structp, png_infop, png_bytep, int, png_color_16p);

#define png_get_uint_16(buf) ((png_uint_16)(((png_uint_32)(*(buf)) << 8) + (png_uint_32)(*((buf) + 1))))

#define PNG_MAX_PALETTE_LENGTH 256
#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_PLTE 0x02
#define PNG_HAVE_IDAT 0x04
#define PNG_INFO_tRNS 0x0010
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_PALETTE 3

void png_handle_tRNS(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   png_byte readbuf[PNG_MAX_PALETTE_LENGTH];

   if (!(png_ptr->mode & PNG_HAVE_IHDR))
   {
      png_error(png_ptr, "Missing IHDR before tRNS");
      __assume(0);
   }

   else if (png_ptr->mode & PNG_HAVE_IDAT)
   {
      png_warning(png_ptr, "Invalid tRNS after IDAT");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_tRNS))
   {
      png_warning(png_ptr, "Duplicate tRNS chunk");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (png_ptr->color_type == PNG_COLOR_TYPE_GRAY)
   {
      png_byte buf[2];

      if (length != 2)
      {
         png_warning(png_ptr, "Incorrect tRNS chunk length");
         png_crc_finish(png_ptr, length);
         return;
      }

      png_read_data(png_ptr, buf, 2);
      png_calculate_crc(png_ptr, buf, 2);
      png_ptr->num_trans = 1;
      png_ptr->trans_color.gray = png_get_uint_16(buf);
   }

   else if (png_ptr->color_type == PNG_COLOR_TYPE_RGB)
   {
      png_byte buf[6];

      if (length != 6)
      {
         png_warning(png_ptr, "Incorrect tRNS chunk length");
         png_crc_finish(png_ptr, length);
         return;
      }

      png_read_data(png_ptr, buf, (png_size_t)length);
      png_calculate_crc(png_ptr, buf, (png_size_t)length);
      png_ptr->num_trans = 1;
      png_ptr->trans_color.red = png_get_uint_16(buf);
      png_ptr->trans_color.green = png_get_uint_16(buf + 2);
      png_ptr->trans_color.blue = png_get_uint_16(buf + 4);
   }

   else if (png_ptr->color_type == PNG_COLOR_TYPE_PALETTE)
   {
      if (!(png_ptr->mode & PNG_HAVE_PLTE))
      {
         png_warning(png_ptr, "Missing PLTE before tRNS");
      }

      if (length > (png_uint_32)png_ptr->num_palette ||
          length > PNG_MAX_PALETTE_LENGTH)
      {
         png_warning(png_ptr, "Incorrect tRNS chunk length");
         png_crc_finish(png_ptr, length);
         return;
      }

      if (length == 0)
      {
         png_warning(png_ptr, "Zero length tRNS chunk");
         png_crc_finish(png_ptr, length);
         return;
      }

      png_read_data(png_ptr, readbuf, (png_size_t)length);
      png_calculate_crc(png_ptr, readbuf, (png_size_t)length);
      png_ptr->num_trans = (png_uint_16)length;
   }

   else
   {
      png_warning(png_ptr, "tRNS chunk not allowed with alpha channel");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (png_crc_finish(png_ptr, 0))
   {
      png_ptr->num_trans = 0;
      return;
   }

   png_set_tRNS(png_ptr, info_ptr, readbuf, png_ptr->num_trans,
       &(png_ptr->trans_color));
}
