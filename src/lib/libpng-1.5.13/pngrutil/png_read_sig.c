// src: libpng 1.5.13 pngrutil.c (stock), png_read_sig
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
  char pad158[0x210-0x158];
  png_uint_32 chunk_name;
  char pad214[0x275-0x214];
  png_byte sig_bytes;
  char pad276[0x4b0-0x276];
  png_uint_32 io_state;
};

struct png_info_def {
  char pad0[0x2c];
  png_byte signature[8];
};

extern void png_read_data(png_structp, png_bytep, png_size_t);
extern int png_sig_cmp(png_const_bytep, png_size_t, png_size_t);
extern void png_error(png_structp, const char *);

void png_read_sig(png_structp png_ptr, png_infop info_ptr)
{
   png_size_t num_checked, num_to_check;

   if (png_ptr->sig_bytes >= 8)
      return;

   num_checked = png_ptr->sig_bytes;
   num_to_check = 8 - num_checked;

   png_ptr->io_state = 0x11;

   png_read_data(png_ptr, &(info_ptr->signature[num_checked]), num_to_check);
   png_ptr->sig_bytes = 8;

   if (png_sig_cmp(info_ptr->signature, num_checked, num_to_check))
   {
      if (num_checked < 4 &&
          png_sig_cmp(info_ptr->signature, num_checked, num_to_check - 4))
      {
         png_error(png_ptr, "Not a PNG file");
         __assume(0);
      }
      else
      {
         png_error(png_ptr, "PNG file corrupted by ASCII conversion");
         __assume(0);
      }
   }

   if (num_checked < 3)
      png_ptr->mode |= 0x1000;
}
