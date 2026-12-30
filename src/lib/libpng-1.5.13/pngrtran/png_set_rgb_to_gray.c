/* libpng 1.5.13 pngrtran.c: png_set_rgb_to_gray */
typedef struct png_s png_struct;
#define NULL 0
typedef png_struct *png_structp;

extern int png_fixed(png_structp, double, const char *);
extern void png_set_rgb_to_gray_fixed(png_structp, int, int, int);

void png_set_rgb_to_gray(png_structp png_ptr, int error_action, double red,
    double green)
{
   if (png_ptr == NULL)
      return;

   png_set_rgb_to_gray_fixed(png_ptr, error_action,
      png_fixed(png_ptr, red, "rgb to gray red coefficient"),
      png_fixed(png_ptr, green, "rgb to gray green coefficient"));
}
