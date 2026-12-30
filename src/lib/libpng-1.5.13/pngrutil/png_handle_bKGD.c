#include "f4_common.h"

// src: PDB 1.10.155 - libpng 1.5.13 png_handle_bKGD

typedef unsigned char png_byte;
typedef unsigned int png_uint_32;
typedef unsigned short png_uint_16;
typedef size_t png_size_t;

struct png_color_8
{
    png_byte red;
    png_byte green;
    png_byte blue;
};

struct png_color_16
{
    png_byte index;
    png_uint_16 red;
    png_uint_16 green;
    png_uint_16 blue;
    png_uint_16 gray;
};

struct png_struct_def
{
    unsigned char pad00[0x154];
    png_uint_32 mode;                  /* 0x154 */
    unsigned char pad158[0x100];
    struct png_color_8 *palette;       /* 0x258 */
    unsigned char pad260[0xf];
    png_byte color_type;               /* 0x26f */
};

struct png_info_def
{
    unsigned char pad00[8];
    png_uint_32 valid;                 /* 0x8 */
    unsigned char pad0c[0x14];
    png_uint_16 num_palette;           /* 0x20 */
};

typedef struct png_struct_def *png_structp;
typedef struct png_info_def *png_infop;

__declspec(noreturn) void png_error(png_structp png_ptr, const char *message);  /* png_error */
void png_warning(png_structp png_ptr, const char *message);
void png_read_data(png_structp png_ptr, png_byte *data, png_size_t length);        /* png_read_data */
void png_calculate_crc(png_structp png_ptr, const png_byte *data, png_size_t length);
int png_crc_finish(png_structp png_ptr, png_uint_32 skip);
void png_set_bKGD(png_structp png_ptr, png_infop info_ptr, struct png_color_16 *background);

static __forceinline png_uint_16 png_get_uint_16(const png_byte *buf)
{
    return (png_uint_16)(((png_uint_32)buf[0] << 8) + (png_uint_32)buf[1]);
}

void png_handle_bKGD(png_structp png_ptr, png_infop info_ptr, png_uint_32 length)
{
    png_size_t truelen;
    png_byte buf[6];
    struct png_color_16 background;

    if (!(png_ptr->mode & 0x01))
        png_error(png_ptr, "Missing IHDR before bKGD");

    else if (png_ptr->mode & 0x04)
    {
        png_warning(png_ptr, "Invalid bKGD after IDAT");
        png_crc_finish(png_ptr, length);
        return;
    }

    else if (png_ptr->color_type == 3 && !(png_ptr->mode & 0x02))
    {
        png_warning(png_ptr, "Missing PLTE before bKGD");
        png_crc_finish(png_ptr, length);
        return;
    }

    else if (info_ptr != NULL && (info_ptr->valid & 0x20))
    {
        png_warning(png_ptr, "Duplicate bKGD chunk");
        png_crc_finish(png_ptr, length);
        return;
    }

    if (png_ptr->color_type == 3)
        truelen = 1;
    else if (png_ptr->color_type & 2)
        truelen = 6;
    else
        truelen = 2;

    if (length != truelen)
    {
        png_warning(png_ptr, "Incorrect bKGD chunk length");
        png_crc_finish(png_ptr, length);
        return;
    }

    png_read_data(png_ptr, buf, truelen);
    png_calculate_crc(png_ptr, buf, truelen);

    if (png_crc_finish(png_ptr, 0))
        return;

    if (png_ptr->color_type == 3)
    {
        background.index = buf[0];

        if (info_ptr && info_ptr->num_palette)
        {
            if (buf[0] >= info_ptr->num_palette)
            {
                png_warning(png_ptr, "Incorrect bKGD chunk index value");
                return;
            }
            background.red = (png_uint_16)png_ptr->palette[buf[0]].red;
            background.green = (png_uint_16)png_ptr->palette[buf[0]].green;
            background.blue = (png_uint_16)png_ptr->palette[buf[0]].blue;
        }
        else
            background.red = background.green = background.blue = 0;

        background.gray = 0;
    }
    else if (!(png_ptr->color_type & 2))
    {
        background.index = 0;
        background.red =
        background.green =
        background.blue =
        background.gray = png_get_uint_16(buf);
    }
    else
    {
        background.index = 0;
        background.red = png_get_uint_16(buf);
        background.green = png_get_uint_16(buf + 2);
        background.blue = png_get_uint_16(buf + 4);
        background.gray = 0;
    }

    png_set_bKGD(png_ptr, info_ptr, &background);
}
