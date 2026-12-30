// src: libpng 1.5.13 pngrutil.c (stock), png_handle_hIST
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned short png_uint_16;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;

typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;
typedef png_uint_16 *png_uint_16p;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef struct png_info_def png_info;
typedef png_info *png_infop;

struct png_struct_def {
  char pad000[0x154];
  png_uint_32 mode;
  char pad158[0x108];
  png_uint_16 num_palette;
};

struct png_info_def {
  char pad0[8];
  png_uint_32 valid;
};

extern __declspec(noreturn) void png_error(png_structp, const char *);
extern void png_warning(png_structp, const char *);
extern int png_crc_finish(png_structp, png_uint_32);
extern void png_read_data(png_structp, png_bytep, png_size_t);
extern png_uint_32 png_calculate_crc(png_structp, png_const_bytep, png_size_t);
extern void png_set_hIST(png_structp, png_infop, png_uint_16p);


#define PNG_HAVE_IHDR 0x01
#define PNG_HAVE_PLTE 0x02
#define PNG_HAVE_IDAT 0x04
#define PNG_MAX_PALETTE_LENGTH 256
#define PNG_INFO_hIST 0x0040

#define png_get_uint_16(buf) ((png_uint_16)(((unsigned int)(*(buf)) << 8) + ((unsigned int)(*((buf) + 1)))))

void png_handle_hIST(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
   unsigned int num, i;
   png_uint_16 readbuf[PNG_MAX_PALETTE_LENGTH];

   if (!(png_ptr->mode & PNG_HAVE_IHDR))
      png_error(png_ptr, "Missing IHDR before hIST");

   else if (png_ptr->mode & PNG_HAVE_IDAT)
   {
      png_warning(png_ptr, "Invalid hIST after IDAT");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (!(png_ptr->mode & PNG_HAVE_PLTE))
   {
      png_warning(png_ptr, "Missing PLTE before hIST");
      png_crc_finish(png_ptr, length);
      return;
   }

   else if (info_ptr != NULL && (info_ptr->valid & PNG_INFO_hIST))
   {
      png_warning(png_ptr, "Duplicate hIST chunk");
      png_crc_finish(png_ptr, length);
      return;
   }

   if (length > 2*PNG_MAX_PALETTE_LENGTH ||
       length != (unsigned int) (2*png_ptr->num_palette))
   {
      png_warning(png_ptr, "Incorrect hIST chunk length");
      png_crc_finish(png_ptr, length);
      return;
   }

   num = length / 2 ;

   for (i = 0; i < num; i++)
   {
      png_byte buf[2];

      png_read_data(png_ptr, buf, 2);
      png_calculate_crc(png_ptr, buf, 2);
      readbuf[i] = png_get_uint_16(buf);
   }

   if (png_crc_finish(png_ptr, 0))
      return;

   png_set_hIST(png_ptr, info_ptr, readbuf);
}
