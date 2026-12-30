// src: libpng 1.5.13 pngerror.c (stock), png_chunk_warning
typedef struct _iobuf { char pad[0x30]; } FILE;
#define NULL 0
extern FILE *__cdecl __iob_func(void);
extern int __cdecl fprintf(FILE *, const char *, ...);
#define stderr (__iob_func() + 2)

typedef unsigned int png_uint_32;
typedef char *png_charp;
typedef const char *png_const_charp;
typedef unsigned char png_byte;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef void (*png_error_ptr)(png_structp, png_const_charp);

struct png_struct_def {
  char pad000[0x110];
  png_error_ptr warning_fn;   /* 0x110 */
};

extern void png_format_buffer(png_structp, png_charp, png_const_charp);
extern void png_warning(png_structp, png_const_charp);

#define PNG_MAX_ERROR_TEXT 64

static __inline void png_warning_inline(png_structp png_ptr,
    png_const_charp warning_message)
{
   int offset = 0;

   if (png_ptr != NULL)
   {
      if (*warning_message == '#')
      {
         for (offset = 1; offset < 15; offset++)
            if (warning_message[offset] == ' ')
               break;
      }
   }

   if (png_ptr != NULL && png_ptr->warning_fn != NULL)
      (*(png_ptr->warning_fn))(png_ptr, warning_message + offset);

   else
   {
      fprintf(stderr, "libpng warning: %s", warning_message + offset);
      fprintf(stderr, "\n");
   }
}

void png_chunk_warning(png_structp png_ptr, png_const_charp warning_message)
{
   char msg[18 + PNG_MAX_ERROR_TEXT];

   if (png_ptr == NULL)
      png_warning(png_ptr, warning_message);

   else
   {
      png_format_buffer(png_ptr, msg, warning_message);
      png_warning_inline(png_ptr, msg);
   }
}
