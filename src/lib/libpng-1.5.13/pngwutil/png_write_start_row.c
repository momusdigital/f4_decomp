// src: libpng 1.5.13 pngwutil.c (stock), png_write_start_row
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef size_t png_alloc_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x15c];
  png_uint_32 transformations;      /* 0x15c */
  char pad160[0x170-0x160];
  png_bytep next_out;               /* 0x170 */
  png_uint_32 avail_out;            /* 0x178 */
  char pad17c[0x1b8-0x17c];
  png_bytep zbuf;                   /* 0x1b8 */
  png_uint_32 zbuf_size;            /* 0x1c0 */
  char pad1c4[0x1f0-0x1c4];
  png_uint_32 width;                /* 0x1f0 */
  png_uint_32 height;               /* 0x1f4 */
  png_uint_32 num_rows;             /* 0x1f8 */
  png_uint_32 usr_width;            /* 0x1fc */
  png_size_t rowbytes;              /* 0x200 */
  char pad208[0x218-0x208];
  png_bytep prev_row;               /* 0x218 */
  png_bytep row_buf;                /* 0x220 */
  png_bytep sub_row;                /* 0x228 */
  png_bytep up_row;                 /* 0x230 */
  png_bytep avg_row;                /* 0x238 */
  png_bytep paeth_row;              /* 0x240 */
  char pad248[0x26c-0x248];
  png_byte interlaced;              /* 0x26c */
  char pad26d;
  png_byte do_filter;               /* 0x26e */
  char pad26f[2];
  png_byte usr_bit_depth;           /* 0x271 */
  png_byte pixel_depth;             /* 0x272 */
  char pad273;
  png_byte usr_channels;            /* 0x274 */
  char pad275;
  png_byte maximum_pixel_depth;     /* 0x276 */
  png_byte transformed_pixel_depth; /* 0x277 */
};

extern png_bytep png_malloc(png_structp, png_alloc_size_t);
extern png_bytep png_calloc(png_structp, png_alloc_size_t);
extern void png_zlib_claim(png_structp, int);

#define PNG_FILTER_SUB   0x10
#define PNG_FILTER_UP    0x20
#define PNG_FILTER_AVG   0x40
#define PNG_FILTER_PAETH 0x80
#define PNG_FILTER_VALUE_NONE 0
#define PNG_FILTER_VALUE_SUB 1
#define PNG_FILTER_VALUE_UP 2
#define PNG_FILTER_VALUE_AVG 3
#define PNG_FILTER_VALUE_PAETH 4

void png_write_start_row(png_structp png_ptr)
{
   png_alloc_size_t buf_size;
   int usr_pixel_depth;

   usr_pixel_depth = png_ptr->usr_channels * png_ptr->usr_bit_depth;
#define PNG_ROWBYTES(pixel_bits, width)    ((pixel_bits) >= 8 ?     ((png_size_t)(width) * (((png_size_t)(pixel_bits)) >> 3)) :     ((((png_size_t)(width)) * ((png_size_t)(pixel_bits)) + 7) >> 3))
   buf_size = PNG_ROWBYTES(usr_pixel_depth, png_ptr->width) + 1;

   png_ptr->transformed_pixel_depth = png_ptr->pixel_depth;
   png_ptr->maximum_pixel_depth = (png_byte)usr_pixel_depth;

   png_ptr->row_buf = (png_bytep)png_malloc(png_ptr, buf_size);
   png_ptr->row_buf[0] = PNG_FILTER_VALUE_NONE;

   if (png_ptr->do_filter & PNG_FILTER_SUB)
   {
      png_ptr->sub_row = (png_bytep)png_malloc(png_ptr, png_ptr->rowbytes + 1);
      png_ptr->sub_row[0] = PNG_FILTER_VALUE_SUB;
   }

   if (png_ptr->do_filter & (PNG_FILTER_AVG | PNG_FILTER_UP | PNG_FILTER_PAETH))
   {
      png_ptr->prev_row = (png_bytep)png_calloc(png_ptr, buf_size);

      if (png_ptr->do_filter & PNG_FILTER_UP)
      {
         png_ptr->up_row = (png_bytep)png_malloc(png_ptr,
            png_ptr->rowbytes + 1);
         png_ptr->up_row[0] = PNG_FILTER_VALUE_UP;
      }

      if (png_ptr->do_filter & PNG_FILTER_AVG)
      {
         png_ptr->avg_row = (png_bytep)png_malloc(png_ptr,
             png_ptr->rowbytes + 1);
         png_ptr->avg_row[0] = PNG_FILTER_VALUE_AVG;
      }

      if (png_ptr->do_filter & PNG_FILTER_PAETH)
      {
         png_ptr->paeth_row = (png_bytep)png_malloc(png_ptr,
             png_ptr->rowbytes + 1);
         png_ptr->paeth_row[0] = PNG_FILTER_VALUE_PAETH;
      }
   }

   if (png_ptr->interlaced)
   {
      if (!(png_ptr->transformations & 2))
      {
         png_ptr->num_rows = (png_ptr->height + 7) >> 3;
         png_ptr->usr_width = (png_ptr->width + 7) >> 3;
      }
      else
      {
         png_ptr->num_rows = png_ptr->height;
         png_ptr->usr_width = png_ptr->width;
      }
   }
   else
   {
      png_ptr->num_rows = png_ptr->height;
      png_ptr->usr_width = png_ptr->width;
   }

   png_zlib_claim(png_ptr, 1);
   png_ptr->avail_out = (png_uint_32)png_ptr->zbuf_size;
   png_ptr->next_out = png_ptr->zbuf;
}
