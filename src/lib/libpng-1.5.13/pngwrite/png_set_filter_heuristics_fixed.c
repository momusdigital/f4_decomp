#include "f4_common.h"

/* src: PDB 1.10.155 — libpng 1.5.13 png_set_filter_heuristics_fixed */
int png_init_filter_heuristics(void *png_ptr, int heuristic_method, int num_weights);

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

void png_set_filter_heuristics_fixed(png_structp png_ptr, int heuristic_method,
    int num_weights, const int *filter_weights, const int *filter_costs)
{
    if (!png_init_filter_heuristics(png_ptr, heuristic_method, num_weights))
        return;

    if (heuristic_method == 2) /* PNG_FILTER_HEURISTIC_WEIGHTED */
    {
        int i;
        for (i = 0; i < num_weights; i++)
        {
            if (filter_weights[i] <= 0)
            {
                png_ptr->inv_filter_weights[i] =
                    png_ptr->filter_weights[i] = 256; /* PNG_WEIGHT_FACTOR */
            }
            else
            {
                png_ptr->inv_filter_weights[i] = (unsigned short)
                    ((256 * filter_weights[i] + 50000) / 100000);
                png_ptr->filter_weights[i] = (unsigned short)
                    ((256 * 100000 + (filter_weights[i] / 2)) / filter_weights[i]);
            }
        }

        for (i = 0; i < 5; i++) /* PNG_FILTER_VALUE_LAST */
            if (filter_costs[i] >= 100000) /* PNG_FP_1 */
            {
                unsigned int tmp;

                tmp = 8 * 100000 + (filter_costs[i] / 2);
                tmp /= filter_costs[i];
                png_ptr->inv_filter_costs[i] = (unsigned short)tmp;

                tmp = 8 * filter_costs[i] + 50000; /* PNG_FP_HALF */
                tmp /= 100000;
                png_ptr->filter_costs[i] = (unsigned short)tmp;
            }
    }
}
