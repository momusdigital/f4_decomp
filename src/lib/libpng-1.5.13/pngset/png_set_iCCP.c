// src: libpng 1.5.13 stock source (pngset.c, png_set_iCCP)
#include <windows.h>
#include <string.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned __int64 png_size_t;
typedef void *png_voidp;
typedef char *png_charp;
typedef png_byte *png_bytep;
typedef const char *png_const_charp;
typedef const png_byte *png_const_bytep;
typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef struct png_info_def png_info;
typedef png_info *png_infop;

struct png_info_def
{
   unsigned char pad0[8];
   png_uint_32 valid;
   unsigned char pad1[0xd8];
   png_uint_32 free_me;
   unsigned char pad2[0x10];
   png_charp iccp_name;
   png_bytep iccp_profile;
   png_uint_32 iccp_proflen;
   png_byte iccp_compression;
};

void png_warning(png_structp png_ptr, png_const_charp warning_message);
void png_free(png_structp png_ptr, png_voidp ptr);
png_voidp png_malloc_warn(png_structp png_ptr, png_size_t size);
void png_free_data(png_structp png_ptr, png_infop info_ptr,
    png_uint_32 free_me, int num);

void png_set_iCCP(png_structp png_ptr, png_infop info_ptr,
    png_const_charp name, int compression_type,
    png_const_bytep profile, png_uint_32 proflen)
{
   png_charp new_iccp_name;
   png_bytep new_iccp_profile;
   png_size_t length;

   if (png_ptr == NULL || info_ptr == NULL || name == NULL || profile == NULL)
      return;

   length = lstrlenA(name)+1;
   new_iccp_name = (png_charp)png_malloc_warn(png_ptr, length);

   if (new_iccp_name == NULL)
   {
      png_warning(png_ptr, "Insufficient memory to process iCCP chunk");
      return;
   }

   CopyMemory(new_iccp_name, name, length);
   new_iccp_profile = (png_bytep)png_malloc_warn(png_ptr, proflen);

   if (new_iccp_profile == NULL)
   {
      png_free(png_ptr, new_iccp_name);
      png_warning(png_ptr, "Insufficient memory to process iCCP profile");
      return;
   }

   CopyMemory(new_iccp_profile, profile, (png_size_t)proflen);

   png_free_data(png_ptr, info_ptr, 0x0010, 0);

   info_ptr->iccp_proflen = proflen;
   info_ptr->iccp_name = new_iccp_name;
   info_ptr->iccp_profile = new_iccp_profile;
   info_ptr->iccp_compression = (png_byte)compression_type;
   info_ptr->free_me |= 0x0010;
   info_ptr->valid |= 0x1000;
}
