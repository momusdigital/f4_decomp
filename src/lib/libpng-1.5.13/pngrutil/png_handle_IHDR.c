// src: libpng 1.5.13 pngrutil.c (stock), png_handle_IHDR
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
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
  char pad158[0x98];
  png_uint_32 width, height;
  char pad1f8[8];
  png_size_t rowbytes;
  char pad208[0x64];
  png_byte interlaced;
  char pad26d[2];
  png_byte color_type;
  png_byte bit_depth;
  char pad271[1];
  png_byte pixel_depth;
  png_byte channels;
  char pad274[0x1b8];
  png_byte filter_type;
  char pad42d[0x3b];
  png_byte compression_type;
};

extern void png_error(png_structp, const char *);
extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_set_IHDR(png_structp, png_infop, png_uint_32, png_uint_32,
    int, int, int, int, int);


#define PNG_HAVE_IHDR 0x01
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_PALETTE 3
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_GRAY_ALPHA 4
#define PNG_COLOR_TYPE_RGB_ALPHA 6

#define png_get_uint_32(buf) (((png_uint_32)(*(buf)) << 24) + ((png_uint_32)(*((buf) + 1)) << 16) + ((png_uint_32)(*((buf) + 2)) << 8) + ((png_uint_32)(*((buf) + 3))))

#define PNG_ROWBYTES(pixel_bits, width) ((pixel_bits) >= 8 ? ((png_size_t)(width) * (((png_size_t)(pixel_bits)) >> 3)) : ((((png_size_t)(width) * ((png_size_t)(pixel_bits))) + 7) >> 3))

void png_handle_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   png_byte buf[13];
   png_uint_32 width, height;
   int bit_depth, color_type, compression_type, filter_type;
   int interlace_type;

   if (png_ptr->mode & PNG_HAVE_IHDR)
   {
      png_error(png_ptr, "Out of place IHDR");
      __assume(0);
   }

   if (length != 13)
   {
      png_error(png_ptr, "Invalid IHDR chunk");
      __assume(0);
   }

   png_ptr->mode |= PNG_HAVE_IHDR;

   png_read_data(png_ptr, buf, 13);
   png_calculate_crc(png_ptr, buf, 13);
   png_crc_finish(png_ptr, 0);

   width = png_get_uint_32(buf);
   if (width > 0x7fffffff)
   {
      png_error(png_ptr, "PNG unsigned integer out of range");
      __assume(0);
   }

   height = png_get_uint_32(buf + 4);
   if (height > 0x7fffffff)
   {
      png_error(png_ptr, "PNG unsigned integer out of range");
      __assume(0);
   }

   bit_depth = buf[8];
   color_type = buf[9];
   compression_type = buf[10];
   filter_type = buf[11];
   interlace_type = buf[12];

   png_ptr->width = width;
   png_ptr->height = height;
   png_ptr->bit_depth = (png_byte)bit_depth;
   png_ptr->interlaced = (png_byte)interlace_type;
   png_ptr->color_type = (png_byte)color_type;
   png_ptr->filter_type = (png_byte)filter_type;
   png_ptr->compression_type = (png_byte)compression_type;

   switch (png_ptr->color_type)
   {
      default:
      case PNG_COLOR_TYPE_GRAY:
      case PNG_COLOR_TYPE_PALETTE:
         png_ptr->channels = 1;
         break;

      case PNG_COLOR_TYPE_RGB:
         png_ptr->channels = 3;
         break;

      case PNG_COLOR_TYPE_GRAY_ALPHA:
         png_ptr->channels = 2;
         break;

      case PNG_COLOR_TYPE_RGB_ALPHA:
         png_ptr->channels = 4;
         break;
   }

   png_ptr->pixel_depth = (png_byte)(png_ptr->bit_depth *
   png_ptr->channels);
   png_ptr->rowbytes = PNG_ROWBYTES(png_ptr->pixel_depth, png_ptr->width);

   png_set_IHDR(png_ptr, info_ptr, width, height, bit_depth,
       color_type, interlace_type, compression_type, filter_type);
}
