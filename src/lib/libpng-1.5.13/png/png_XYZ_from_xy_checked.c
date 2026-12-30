// src: libpng 1.5.13 png.c (stock), png_XYZ_from_xy_checked
typedef int png_fixed_point;

typedef struct png_xy {
   png_fixed_point redx, redy;
   png_fixed_point greenx, greeny;
   png_fixed_point bluex, bluey;
   png_fixed_point whitex, whitey;
} png_xy;

typedef struct png_XYZ {
   png_fixed_point redX, redY, redZ;
   png_fixed_point greenX, greenY, greenZ;
   png_fixed_point blueX, blueY, blueZ;
} png_XYZ;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;

extern int png_XYZ_from_xy(png_XYZ *XYZ, png_xy xy);
extern void png_warning(png_structp, const char *);
extern void png_error(png_structp, const char *);

int png_XYZ_from_xy_checked(png_structp png_ptr, png_XYZ *XYZ, png_xy xy)
{
   switch (png_XYZ_from_xy(XYZ, xy))
   {
      case 0: /* success */
         return 1;

      case 1:
         png_warning(png_ptr,
            "extreme cHRM chunk cannot be converted to tristimulus values");
         break;

      default:
         png_error(png_ptr, "internal error in png_XYZ_from_xy");
         __assume(0);
   }

   /* ERROR RETURN */
   return 0;
}
