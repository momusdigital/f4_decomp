/* libpng 1.5.13 pngrtran.c: png_init_rgb_transformations */
typedef unsigned short png_uint_16;
typedef unsigned int png_uint_32;
typedef unsigned char png_byte;

typedef struct png_s png_struct;
typedef png_struct *png_structp;

typedef struct png_color_16_s {
  png_uint_16 index;
  png_uint_16 red;
  png_uint_16 green;
  png_uint_16 blue;
  png_uint_16 gray;
} png_color_16;

struct png_s {
  char pad000[0x158];
  png_uint_32 flags;               /* 0x158 */
  png_uint_32 transformations;     /* 0x15c */
  char pad160[0x268 - 0x160];
  png_uint_16 num_trans;           /* 0x268 */
  char pad26a[0x26f - 0x26a];
  png_byte color_type;             /* 0x26f */
  png_byte bit_depth;              /* 0x270 */
  char pad271[0x288 - 0x271];
  png_color_16 background;         /* 0x288 */
  char pad292[0x308 - 0x292];
  png_color_16 trans_color;        /* 0x308 */
};

#define PNG_COLOR_MASK_COLOR 2
#define PNG_COLOR_MASK_ALPHA 4

#define PNG_ENCODE_ALPHA          0x800000
#define PNG_FLAG_OPTIMIZE_ALPHA   0x2000
#define PNG_COMPOSE               0x0080
#define PNG_BACKGROUND_EXPAND     0x0100
#define PNG_EXPAND                0x1000
#define PNG_EXPAND_tRNS           0x2000000

void png_init_rgb_transformations(png_structp png_ptr)
{
   int input_has_alpha = (png_ptr->color_type & PNG_COLOR_MASK_ALPHA) != 0;
   int input_has_transparency = png_ptr->num_trans > 0;

   if (!input_has_alpha)
   {
      png_ptr->transformations &= ~PNG_ENCODE_ALPHA;
      png_ptr->flags &= ~PNG_FLAG_OPTIMIZE_ALPHA;

      if (!input_has_transparency)
         png_ptr->transformations &= ~(PNG_COMPOSE | PNG_BACKGROUND_EXPAND);
   }

   if ((png_ptr->transformations & PNG_BACKGROUND_EXPAND) &&
       (png_ptr->transformations & PNG_EXPAND) &&
       !(png_ptr->color_type & PNG_COLOR_MASK_COLOR))
   {
      int gray = png_ptr->background.gray;
      int trans_gray = png_ptr->trans_color.gray;

      switch (png_ptr->bit_depth)
      {
         case 1:
            gray *= 0xff;
            trans_gray *= 0xff;
            break;

         case 2:
            gray *= 0x55;
            trans_gray *= 0x55;
            break;

         case 4:
            gray *= 0x11;
            trans_gray *= 0x11;
            break;

         default:
         case 8:
         case 16:
            break;
      }

      png_ptr->background.red = png_ptr->background.green =
         png_ptr->background.blue = (png_uint_16)gray;

      if (!(png_ptr->transformations & PNG_EXPAND_tRNS))
      {
         png_ptr->trans_color.red = png_ptr->trans_color.green =
            png_ptr->trans_color.blue = (png_uint_16)trans_gray;
      }
   }
}
