#include "f4_common.h"

/* src: PDB 1.10.155 — libpng 1.5.13 png_init_filter_heuristics */

void png_reset_filter_heuristics(void *png_ptr);
void png_warning(void *png_ptr, const char *message);
void *png_malloc(void *png_ptr, size_t size);

struct png_struct_def
{
    unsigned char pad00[0x3a8];
    unsigned char heuristic_method;      /* 0x3a8 */
    unsigned char num_prev_filters;      /* 0x3a9 */
    unsigned char pad3aa[6];
    unsigned char *prev_filters;         /* 0x3b0 */
    unsigned short *filter_weights;      /* 0x3b8 */
    unsigned short *inv_filter_weights;  /* 0x3c0 */
    unsigned short *filter_costs;        /* 0x3c8 */
    unsigned short *inv_filter_costs;    /* 0x3d0 */
};

typedef struct png_struct_def *png_structp;

int png_init_filter_heuristics(png_structp png_ptr, int heuristic_method,
    int num_weights)
{
    if (png_ptr == NULL)
        return 0;

    png_reset_filter_heuristics(png_ptr);

    if (heuristic_method == 2) /* PNG_FILTER_HEURISTIC_WEIGHTED */
    {
        int i;

        if (num_weights > 0)
        {
            png_ptr->prev_filters = (unsigned char *)png_malloc(png_ptr,
                (unsigned int)(sizeof(unsigned char) * num_weights));

            for (i = 0; i < num_weights; i++)
                png_ptr->prev_filters[i] = 255;

            png_ptr->filter_weights = (unsigned short *)png_malloc(png_ptr,
                (unsigned int)(sizeof(unsigned short) * num_weights));

            png_ptr->inv_filter_weights = (unsigned short *)png_malloc(png_ptr,
                (unsigned int)(sizeof(unsigned short) * num_weights));

            for (i = 0; i < num_weights; i++)
                png_ptr->inv_filter_weights[i] =
                    png_ptr->filter_weights[i] = 256;

            png_ptr->num_prev_filters = (unsigned char)num_weights;
        }

        if (png_ptr->filter_costs == NULL)
        {
            png_ptr->filter_costs = (unsigned short *)png_malloc(png_ptr,
                (unsigned int)(sizeof(unsigned short) * 5));

            png_ptr->inv_filter_costs = (unsigned short *)png_malloc(png_ptr,
                (unsigned int)(sizeof(unsigned short) * 5));
        }

        for (i = 0; i < 5; i++)
            png_ptr->inv_filter_costs[i] =
                png_ptr->filter_costs[i] = 8;

        png_ptr->heuristic_method = 2;

        return 1;
    }
    else if (heuristic_method == 0 || heuristic_method == 1)
    {
        return 1;
    }
    else
    {
        png_warning(png_ptr, "Unknown filter heuristic method");
        return 0;
    }
}
