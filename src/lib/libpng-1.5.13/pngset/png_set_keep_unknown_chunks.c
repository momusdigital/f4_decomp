// src: libpng 1.5.13 stock source (pngset.c, png_set_keep_unknown_chunks)
#include <windows.h>
#include <string.h>

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned __int64 png_size_t;
typedef void *png_voidp;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;
typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

struct png_struct_def
{
   unsigned char pad0[0x158];
   png_uint_32 flags;
   unsigned char pad1[0x3f8 - 0x15c];
   png_uint_32 free_me;
   unsigned char pad2[0x410 - 0x3fc];
   int num_chunk_list;
   unsigned char pad3[0x418 - 0x414];
   png_bytep chunk_list;
};

void png_free(png_structp png_ptr, png_voidp ptr);
png_voidp png_malloc(png_structp png_ptr, png_size_t size);

void png_set_keep_unknown_chunks(png_structp png_ptr, int keep,
    png_const_bytep chunk_list, int num_chunks)
{
   png_bytep new_list, p;
   int i, old_num_chunks;

   if (png_ptr == NULL)
      return;

   if (num_chunks == 0)
   {
      if (keep == 3 || keep == 2)
         png_ptr->flags |= 0x8000;

      else
         png_ptr->flags &= ~0x8000;

      if (keep == 3)
         png_ptr->flags |= 0x10000;

      else
         png_ptr->flags &= ~0x10000;

      return;
   }

   if (chunk_list == NULL)
      return;

   old_num_chunks = png_ptr->num_chunk_list;
   new_list=(png_bytep)png_malloc(png_ptr,
       (png_size_t)(5*(num_chunks + old_num_chunks)));

   if (png_ptr->chunk_list != NULL)
   {
      CopyMemory(new_list, png_ptr->chunk_list,
          (png_size_t)(5*old_num_chunks));
      png_free(png_ptr, png_ptr->chunk_list);
      png_ptr->chunk_list=NULL;
   }

   CopyMemory(new_list + 5*old_num_chunks, chunk_list,
       (png_size_t)(5*num_chunks));

   for (p = new_list + 5*old_num_chunks + 4, i = 0; i<num_chunks; i++, p += 5)
      *p=(png_byte)keep;

   png_ptr->num_chunk_list = old_num_chunks + num_chunks;
   png_ptr->chunk_list = new_list;
   png_ptr->free_me |= 0x400;
}
