/* libpng 1.5.13 pngwutil.c: png_write_finish_row */
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned short png_uint_16;
typedef size_t png_size_t;
typedef png_byte *png_bytep;

typedef struct z_stream_s {
  png_byte *next_in;
  unsigned int avail_in;
  unsigned long total_in;
  png_byte *next_out;
  unsigned int avail_out;
  unsigned long total_out;
  char *msg;
  void *state;
  void *zalloc;
  void *zfree;
  void *opaque;
  int data_type;
  unsigned long adler;
  unsigned long reserved;
} z_stream;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x15c];
  png_uint_32 transformations;
  z_stream zstream;
  png_bytep zbuf;
  png_uint_32 zbuf_size;
  char pad1c4[0x1f0 - 0x1c4];
  png_uint_32 width;
  png_uint_32 height;
  png_uint_32 num_rows;
  png_uint_32 usr_width;
  png_size_t rowbytes;
  png_uint_32 iwidth;
  png_uint_32 row_number;
  png_uint_32 chunk_name;
  png_bytep prev_row;
  char pad220[0x26c - 0x220];
  png_byte interlaced;
  png_byte pass;
  char pad26e[0x271 - 0x26e];
  png_byte usr_bit_depth;
  char pad272[0x274 - 0x272];
  png_byte usr_channels;
};

extern int deflate(z_stream *, int);
extern void png_write_IDAT(png_structp, png_bytep, png_size_t);
extern void png_zlib_release(png_structp);
extern void png_error(png_structp, const char *);

#define PNG_INTERLACE 0x02
#define PNG_ROWBYTES(pixel_bits, width) ((pixel_bits) >= 8 ? ((png_size_t)(width) * (((png_size_t)(pixel_bits)) >> 3)) : ((((png_size_t)(width) * ((png_size_t)(pixel_bits))) + 7) >> 3))
#define Z_OK 0
#define Z_STREAM_END 1
#define Z_FINISH 4
#define Z_BINARY 0

extern const png_byte __ImageBase[];

#define PNG_PASS_START(i) __ImageBase[0x302cd20 + (i)]
#define PNG_PASS_INC(i) __ImageBase[0x302cd28 + (i)]
#define PNG_PASS_YSTART(i) __ImageBase[0x302cd30 + (i)]
#define PNG_PASS_YINC(i) __ImageBase[0x302cd38 + (i)]

void png_write_finish_row(png_structp png_ptr)
{
   int ret;

   png_ptr->row_number++;

   if (png_ptr->row_number < png_ptr->num_rows)
      return;

   if (png_ptr->interlaced)
   {
      png_ptr->row_number = 0;
      if (png_ptr->transformations & PNG_INTERLACE)
         png_ptr->pass++;

      else
      {
         do
         {
            png_ptr->pass++;

            if (png_ptr->pass >= 7)
               break;

            png_ptr->usr_width = (png_ptr->width +
                PNG_PASS_INC(png_ptr->pass) - 1 -
                PNG_PASS_START(png_ptr->pass)) /
                PNG_PASS_INC(png_ptr->pass);

            png_ptr->num_rows = (png_ptr->height +
                PNG_PASS_YINC(png_ptr->pass) - 1 -
                PNG_PASS_YSTART(png_ptr->pass)) /
                PNG_PASS_YINC(png_ptr->pass);

            if (png_ptr->transformations & PNG_INTERLACE)
               break;
         } while (png_ptr->usr_width == 0 || png_ptr->num_rows == 0);
      }

      if (png_ptr->pass < 7)
      {
         if (png_ptr->prev_row != NULL)
            memset(png_ptr->prev_row, 0,
                PNG_ROWBYTES(png_ptr->usr_channels *
                png_ptr->usr_bit_depth, png_ptr->width) + 1);

         return;
      }
   }

   do
   {
      ret = deflate(&png_ptr->zstream, Z_FINISH);

      if (ret == Z_OK)
      {
         if (!(png_ptr->zstream.avail_out))
         {
            png_write_IDAT(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
            png_ptr->zstream.next_out = png_ptr->zbuf;
            png_ptr->zstream.avail_out = png_ptr->zbuf_size;
         }
      }

      else if (ret != Z_STREAM_END)
      {
         if (png_ptr->zstream.msg != NULL)
         {
            png_error(png_ptr, png_ptr->zstream.msg);
            __assume(0);
         }

         else
         {
            png_error(png_ptr, "zlib error");
            __assume(0);
         }
      }
   } while (ret != Z_STREAM_END);

   if (png_ptr->zstream.avail_out < png_ptr->zbuf_size)
   {
      png_write_IDAT(png_ptr, png_ptr->zbuf,
          (png_size_t)(png_ptr->zbuf_size - png_ptr->zstream.avail_out));
   }

   png_zlib_release(png_ptr);
   png_ptr->zstream.data_type = Z_BINARY;
}
