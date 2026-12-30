// src: libpng 1.5.13 pngwutil.c (stock), png_write_oFFs
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x254];
  png_uint_32 crc;
  char pad258[0x258];
  png_uint_32 io_state;
};



static __inline void png_save_uint_32(png_bytep buf, png_uint_32 i)
{
   buf[0] = (png_byte)((i >> 24) & 0xff);
   buf[1] = (png_byte)((i >> 16) & 0xff);
   buf[2] = (png_byte)((i >> 8) & 0xff);
   buf[3] = (png_byte)(i & 0xff);
}

static __inline void png_save_int_32(png_bytep buf, png_int_32 i)
{
   buf[0] = (png_byte)((i >> 24) & 0xff);
   buf[1] = (png_byte)((i >> 16) & 0xff);
   buf[2] = (png_byte)((i >> 8) & 0xff);
   buf[3] = (png_byte)(i & 0xff);
}

extern void png_warning(png_structp, const char *);
extern void png_write_chunk_header(png_structp, png_uint_32, png_uint_32);
extern void png_write_data(png_structp, png_const_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);

void png_write_oFFs(png_structp png_ptr, png_int_32 x_offset, png_int_32 y_offset, int unit_type)
{
   png_byte buf[9];

   if (unit_type >= 2)
      png_warning(png_ptr, "Unrecognized unit type for oFFs chunk");

   png_save_int_32(buf, x_offset);
   png_save_int_32(buf + 4, y_offset);

   buf[8] = (png_byte)unit_type;

   if (png_ptr == NULL)
      return;

   png_write_chunk_header(png_ptr, 0x6f464673, (png_uint_32)9);
   png_write_data(png_ptr, buf, (png_size_t)9);
   png_calculate_crc(png_ptr, buf, (png_size_t)9);

   {
      png_byte crcbuf[4];
      png_ptr->io_state = 0x82;
      png_save_uint_32(crcbuf, png_ptr->crc);
      png_write_data(png_ptr, crcbuf, (png_size_t)4);
   }
}
