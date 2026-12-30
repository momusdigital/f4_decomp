// src: libpng 1.5.13 pngwutil.c (stock), png_write_hIST
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned short png_uint_16;
typedef size_t png_size_t;
typedef const png_byte *png_const_bytep;
typedef const png_uint_16 *png_const_uint_16p;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x254];
  png_uint_32 crc;
  char pad258[8];
  png_uint_16 num_palette;
  char pad262[0x24e];
  png_uint_32 io_state;
};

extern void png_warning(png_structp, const char *);
extern void png_write_chunk_header(png_structp, png_uint_32, png_uint_32);
extern void png_write_data(png_structp, png_const_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);

void png_write_hIST(png_structp png_ptr, png_const_uint_16p hist, int num_hist)
{
   int i;
   png_byte buf[3];

   if (num_hist > (int)png_ptr->num_palette)
   {
      png_warning(png_ptr, "Invalid number of histogram entries specified");
      return;
   }

   png_write_chunk_header(png_ptr, 0x68495354, (png_uint_32)(num_hist * 2));

   for (i = 0; i < num_hist; i++)
   {
      unsigned int h = hist[i];
      buf[0] = (png_byte)((h >> 8) & 0xff);
      buf[1] = (png_byte)(h & 0xff);
      png_write_data(png_ptr, buf, (png_size_t)2);
      png_calculate_crc(png_ptr, buf, (png_size_t)2);
   }

   {
      png_byte crcbuf[4];
      png_uint_32 crc = png_ptr->crc;
      png_ptr->io_state = 0x82;
      crcbuf[0] = (png_byte)((crc >> 24) & 0xff);
      crcbuf[1] = (png_byte)((crc >> 16) & 0xff);
      crcbuf[2] = (png_byte)((crc >> 8) & 0xff);
      crcbuf[3] = (png_byte)(crc & 0xff);
      png_write_data(png_ptr, crcbuf, (png_size_t)4);
   }
}
