#include "f4_common.h"
#include <math.h>

/* src: libpng 1.5.13 png_build_16bit_table (static) */

void *png_calloc(void *png_ptr, size_t size);
void *png_malloc(void *png_ptr, size_t size);

struct png_struct_def
{
    unsigned char pad00[0x3a8];
    unsigned char heuristic_method;
    unsigned char num_prev_filters;
    unsigned char pad3aa[6];
    unsigned char *prev_filters;
    unsigned short *filter_weights;
    unsigned short *inv_filter_weights;
    unsigned short *filter_costs;
    unsigned short *inv_filter_costs;
};
typedef struct png_struct_def *png_structp;
typedef unsigned short png_uint_16;
typedef unsigned short *png_uint_16p;
typedef png_uint_16p *png_uint_16pp;

static int png_gamma_significant(int gamma_val)
{
    return gamma_val < 95000 || gamma_val > 105000;
}

void png_build_16bit_table(png_structp png_ptr, png_uint_16pp *ptable,
    unsigned int shift, int gamma_val)
{
    unsigned int num = 1U << (8U - shift);
    unsigned int max = (1U << (16U - shift)) - 1U;
    unsigned int max_by_2 = 1U << (15U - shift);
    unsigned int i;

    png_uint_16pp table = *ptable =
        (png_uint_16pp)png_calloc(png_ptr, num * sizeof(png_uint_16p));

    for (i = 0; i < num; i++)
    {
        png_uint_16p sub_table = table[i] =
            (png_uint_16p)png_malloc(png_ptr, 256 * sizeof(png_uint_16));

        if (png_gamma_significant(gamma_val))
        {
            unsigned int j;
            for (j = 0; j < 256; j++)
            {
                unsigned int ig = (j << (8 - shift)) + i;
                double d = floor(65535 * pow(ig / (double)max,
                    gamma_val * .00001) + .5);
                sub_table[j] = (unsigned short)d;
            }
        }
        else
        {
            unsigned int j;
            for (j = 0; j < 256; j++)
            {
                unsigned int ig = (j << (8 - shift)) + i;
                if (shift)
                    ig = (ig * 65535U + max_by_2) / max;
                sub_table[j] = (unsigned short)ig;
            }
        }
    }
}
