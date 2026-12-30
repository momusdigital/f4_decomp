#include "f4_common.h"

// src: PDB 1.10.155 - libpng 1.5.13 png_get_cHRM_XYZ_fixed

struct png_xy
{
    int redx;
    int redy;
    int greenx;
    int greeny;
    int bluex;
    int bluey;
    int whitex;
    int whitey;
};

struct png_XYZ
{
    int redX;
    int redY;
    int redZ;
    int greenX;
    int greenY;
    int greenZ;
    int blueX;
    int blueY;
    int blueZ;
};

struct png_info
{
    unsigned char pad00[8];
    unsigned int valid;
    unsigned char pad0c[0x94];
    int x_white;
    int y_white;
    int x_red;
    int y_red;
    int x_green;
    int y_green;
    int x_blue;
    int y_blue;
};

int png_XYZ_from_xy_checked(void *png_ptr, struct png_XYZ *XYZ, struct png_xy xy);

unsigned int png_get_cHRM_XYZ_fixed(void *png_ptr, const struct png_info *info_ptr,
    int *int_red_X, int *int_red_Y, int *int_red_Z,
    int *int_green_X, int *int_green_Y, int *int_green_Z,
    int *int_blue_X, int *int_blue_Y, int *int_blue_Z)
{
    if (png_ptr != NULL && info_ptr != NULL && (info_ptr->valid & 4))
    {
        struct png_xy xy;
        struct png_XYZ XYZ;

        xy.whitex = info_ptr->x_white;
        xy.whitey = info_ptr->y_white;
        xy.redx = info_ptr->x_red;
        xy.redy = info_ptr->y_red;
        xy.greenx = info_ptr->x_green;
        xy.greeny = info_ptr->y_green;
        xy.bluex = info_ptr->x_blue;
        xy.bluey = info_ptr->y_blue;

        if (png_XYZ_from_xy_checked(png_ptr, &XYZ, xy))
        {
            if (int_red_X != NULL) *int_red_X = XYZ.redX;
            if (int_red_Y != NULL) *int_red_Y = XYZ.redY;
            if (int_red_Z != NULL) *int_red_Z = XYZ.redZ;
            if (int_green_X != NULL) *int_green_X = XYZ.greenX;
            if (int_green_Y != NULL) *int_green_Y = XYZ.greenY;
            if (int_green_Z != NULL) *int_green_Z = XYZ.greenZ;
            if (int_blue_X != NULL) *int_blue_X = XYZ.blueX;
            if (int_blue_Y != NULL) *int_blue_Y = XYZ.blueY;
            if (int_blue_Z != NULL) *int_blue_Z = XYZ.blueZ;

            return 4;
        }
    }

    return 0;
}
