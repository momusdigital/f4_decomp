// src: libpng 1.5.13 pngwutil.c (stock), png_write_PLTE
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned short png_uint_16;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_color_struct {
  png_byte red;
  png_byte green;
  png_byte blue;
} png_color;
typedef const png_color *png_const_colorp;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
  char pad158[0xfc];
  png_uint_32 crc;
  char pad258[0x8];
  png_uint_16 num_palette;
  char pad262[0xd];
  png_byte color_type;
  char pad270[0x1b8];
  png_byte mng_features_permitted;
  char pad429[0x87];
  png_uint_32 io_state;
};

extern __declspec(noreturn) void png_error(png_structp, const char *);
extern void png_warning(png_structp, const char *);
extern void png_write_chunk_header(png_structp, png_uint_32, png_uint_32);
extern void png_write_data(png_structp, png_const_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);


#define PNG_FLAG_MNG_EMPTY_PLTE 0x01
#define PNG_COLOR_TYPE_PALETTE 3
#define PNG_COLOR_MASK_COLOR 2
#define PNG_HAVE_PLTE 0x02
#define PNG_IO_WRITING 0x0002
#define PNG_IO_CHUNK_CRC 0x0080

void png_write_PLTE(png_structp png_ptr, png_const_colorp palette,
    png_uint_32 num_pal)
{
   png_uint_32 i;
   png_const_colorp pal_ptr;
   png_byte buf[3];

   if ((
       !(png_ptr->mng_features_permitted & PNG_FLAG_MNG_EMPTY_PLTE) &&
       num_pal == 0) || num_pal > 256)
   {
      if (png_ptr->color_type == PNG_COLOR_TYPE_PALETTE)
      {
         png_error(png_ptr, "Invalid number of colors in palette");
      }

      else
      {
         png_warning(png_ptr, "Invalid number of colors in palette");
         return;
      }
   }

   if (!(png_ptr->color_type&PNG_COLOR_MASK_COLOR))
   {
      png_warning(png_ptr,
          "Ignoring request to write a PLTE chunk in grayscale PNG");

      return;
   }

   png_ptr->num_palette = (png_uint_16)num_pal;

   png_write_chunk_header(png_ptr, 0x504c5445, (png_uint_32)(num_pal * 3));

   for (i = 0, pal_ptr = palette; i < num_pal; i++, pal_ptr++)
   {
      buf[0] = pal_ptr->red;
      buf[1] = pal_ptr->green;
      buf[2] = pal_ptr->blue;
      png_write_data(png_ptr, buf, (png_size_t)3);
      png_calculate_crc(png_ptr, buf, (png_size_t)3);
   }

   {
      png_byte crcbuf[4];
      png_uint_32 crc = png_ptr->crc;

      crcbuf[0] = (png_byte)(crc >> 24);
      crcbuf[1] = (png_byte)(crc >> 16);
      crcbuf[2] = (png_byte)(crc >> 8);
      crcbuf[3] = (png_byte)crc;
      png_ptr->io_state = PNG_IO_WRITING | PNG_IO_CHUNK_CRC;
      png_write_data(png_ptr, crcbuf, (png_size_t)4);
   }
   png_ptr->mode |= PNG_HAVE_PLTE;
}
