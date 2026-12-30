// src: libpng 1.5.13 pngrutil.c (stock), png_read_chunk_header
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
  char pad158[0x210-0x158];
  png_uint_32 chunk_name;
  char pad214[0x275-0x214];
  png_byte sig_bytes;
  char pad276[0x4b0-0x276];
  png_uint_32 io_state;
};

extern void png_read_data(png_structp, png_bytep, png_size_t);
extern void png_reset_crc(png_structp);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern void png_error(png_structp, const char *);
extern void png_chunk_error(png_structp, const char *);

#define png_get_uint_32(buf) (((png_uint_32)(*(buf)) << 24) + ((png_uint_32)(*((buf) + 1)) << 16) + ((png_uint_32)(*((buf) + 2)) << 8) + ((png_uint_32)(*((buf) + 3))))

#define PNG_CHUNK_FROM_STRING(s) (((png_uint_32)(*(s)) << 24) | ((png_uint_32)(*((s) + 1)) << 16) | ((png_uint_32)(*((s) + 2)) << 8) | (png_uint_32)(*((s) + 3)))

png_uint_32 png_read_chunk_header(png_structp png_ptr)
{
   png_byte buf[8];
   png_uint_32 length;

   png_ptr->io_state = 0x21;

   png_read_data(png_ptr, buf, 8);
   length = png_get_uint_32(buf);

   if (length > 0x7fffffff)
   {
      png_error(png_ptr, "PNG unsigned integer out of range");
      __assume(0);
   }

   png_ptr->chunk_name = PNG_CHUNK_FROM_STRING(buf + 4);

   png_reset_crc(png_ptr);
   png_calculate_crc(png_ptr, buf + 4, 4);

   {
      png_uint_32 chunk_name = png_ptr->chunk_name;
      int i;

      for (i = 1; i <= 4; ++i)
      {
         int c = chunk_name & 0xff;

         if (c < 65 || c > 122 || (c > 90 && c < 97))
         {
            png_chunk_error(png_ptr, "invalid chunk type");
            __assume(0);
         }

         chunk_name >>= 8;
      }
   }

   png_ptr->io_state = 0x41;

   return length;
}
