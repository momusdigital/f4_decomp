// src: libpng 1.5.13 pngwutil.c (stock), png_write_iCCP
#include <stddef.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef size_t png_size_t;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;
typedef char *png_charp;
typedef const char *png_const_charp;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def {
  char pad000[0x254];
  png_uint_32 crc;
  char pad258[0x4b0-0x258];
  png_uint_32 io_state;
};

typedef struct compression_state {
  png_const_bytep input;
  png_size_t input_len;
  int num_output_ptr;
  int max_output_ptr;
  png_bytep *output_ptr;
} compression_state;

extern png_size_t png_check_keyword(png_structp, png_const_charp, png_charp *);
extern void png_warning(png_structp, const char *);
extern int png_text_compress(png_structp, png_const_charp, png_size_t, int, compression_state *);
extern void png_write_chunk_header(png_structp, png_uint_32, png_uint_32);
extern void png_write_chunk_data(png_structp, png_const_bytep, png_size_t);
extern void png_write_compressed_data_out(png_structp, compression_state *, png_size_t);
extern void png_write_chunk_end(png_structp);
extern void png_free(png_structp, void *);

void png_write_iCCP(png_structp png_ptr, png_const_charp name, int compression_type,
    png_const_charp profile, int profile_len)
{
   png_size_t name_len;
   png_charp new_name;
   compression_state comp;
   int embedded_profile_len = 0;

   comp.num_output_ptr = 0;
   comp.max_output_ptr = 0;
   comp.output_ptr = NULL;
   comp.input = NULL;
   comp.input_len = 0;

   if ((name_len = png_check_keyword(png_ptr, name, &new_name)) == 0)
      return;

   if (compression_type != 0)
      png_warning(png_ptr, "Unknown compression type in iCCP chunk");

   if (profile == NULL)
      profile_len = 0;

   if (profile_len > 3)
      embedded_profile_len =
          ((*( (png_const_bytep)profile    ))<<24) |
          ((*( (png_const_bytep)profile + 1))<<16) |
          ((*( (png_const_bytep)profile + 2))<< 8) |
          ((*( (png_const_bytep)profile + 3))    );

   if (embedded_profile_len < 0)
   {
      png_warning(png_ptr,
          "Embedded profile length in iCCP chunk is negative");

      png_free(png_ptr, new_name);
      return;
   }

   if (profile_len < embedded_profile_len)
   {
      png_warning(png_ptr,
          "Embedded profile length too large in iCCP chunk");

      png_free(png_ptr, new_name);
      return;
   }

   if (profile_len > embedded_profile_len)
   {
      png_warning(png_ptr,
          "Truncating profile to actual length in iCCP chunk");

      profile_len = embedded_profile_len;
   }

   if (profile_len)
      profile_len = png_text_compress(png_ptr, profile,
          (png_size_t)profile_len, 0, &comp);

   png_write_chunk_header(png_ptr, 0x69434350,
       (png_uint_32)(name_len + profile_len + 2));

   {
   png_charp out_name = new_name;

   out_name[name_len + 1] = 0x00;

   png_write_chunk_data(png_ptr, (png_bytep)out_name,
       (png_size_t)(name_len + 2));

   if (profile_len)
   {
      png_write_compressed_data_out(png_ptr, &comp, profile_len);
   }

   png_write_chunk_end(png_ptr);
   png_free(png_ptr, out_name);
   }
}
