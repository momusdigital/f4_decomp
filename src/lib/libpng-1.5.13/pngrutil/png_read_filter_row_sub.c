/* src: libpng 1.5.13 png.h and pngconf.h (names and layout) */
typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;

typedef struct png_row_info_struct {
   png_uint_32 width;
   png_size_t rowbytes;
   png_byte color_type;
   png_byte bit_depth;
   png_byte channels;
   png_byte pixel_depth;
} png_row_info, *png_row_infop;

#define PNG_UNUSED(param) (void)param;

/* src: libpng 1.5.13 pngrutil.c */
void png_read_filter_row_sub(png_row_infop row_info, png_bytep row, png_const_bytep prev_row)
{
   png_size_t i;
   png_size_t istop = row_info->rowbytes;
   unsigned int bpp = (row_info->pixel_depth + 7) >> 3;
   png_bytep rp = row + bpp;

   PNG_UNUSED(prev_row)

   for (i = bpp; i < istop; i++)
   {
      *rp = (png_byte)(((int)(*rp) + (int)(*(rp-bpp))) & 0xff);
      rp++;
   }
}
