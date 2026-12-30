#include "f4_common.h"

// src: PDB 1.10.155 - libpng 1.5.13 png_do_unshift

struct png_row_info
{
    unsigned int width;
    unsigned char pad04[4];
    size_t rowbytes;
    unsigned char color_type;
    unsigned char bit_depth;
    unsigned char channels;
    unsigned char pixel_depth;
};

struct png_color_8
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
    unsigned char alpha;
};

void png_do_unshift(struct png_row_info *row_info, unsigned char *row,
    const struct png_color_8 *sig_bits)
{
    int color_type;

    color_type = row_info->color_type;

    if (color_type != 3) /* PNG_COLOR_TYPE_PALETTE */
    {
        int shift[4];
        int channels = 0;
        int bit_depth = row_info->bit_depth;

        if (color_type & 2) /* PNG_COLOR_MASK_COLOR */
        {
            shift[channels++] = bit_depth - sig_bits->red;
            shift[channels++] = bit_depth - sig_bits->green;
            shift[channels++] = bit_depth - sig_bits->blue;
        }
        else
        {
            shift[channels++] = bit_depth - sig_bits->gray;
        }

        if (color_type & 4) /* PNG_COLOR_MASK_ALPHA */
        {
            shift[channels++] = bit_depth - sig_bits->alpha;
        }

        {
            int c, have_shift;

            for (c = have_shift = 0; c < channels; ++c)
            {
                if (shift[c] <= 0 || shift[c] >= bit_depth)
                    shift[c] = 0;
                else
                    have_shift = 1;
            }

            if (!have_shift)
                return;
        }

        switch (bit_depth)
        {
        default:
            break;

        case 2:
        {
            unsigned char *bp = row;
            unsigned char *bp_end = bp + row_info->rowbytes;

            while (bp < bp_end)
            {
                int b = (*bp >> 1) & 0x55;
                *bp++ = (unsigned char)b;
            }
            break;
        }

        case 4:
        {
            unsigned char *bp = row;
            unsigned char *bp_end = bp + row_info->rowbytes;
            int gray_shift = shift[0];
            int mask = 0xf >> gray_shift;

            mask |= mask << 4;

            while (bp < bp_end)
            {
                int b = (*bp >> gray_shift) & mask;
                *bp++ = (unsigned char)b;
            }
            break;
        }

        case 8:
        {
            unsigned char *bp = row;
            unsigned char *bp_end = bp + row_info->rowbytes;
            int channel = 0;

            while (bp < bp_end)
            {
                int b = *bp >> shift[channel];
                if (++channel >= channels)
                    channel = 0;
                *bp++ = (unsigned char)b;
            }
            break;
        }

        case 16:
        {
            unsigned char *bp = row;
            unsigned char *bp_end = bp + row_info->rowbytes;
            int channel = 0;

            while (bp < bp_end)
            {
                int value = (bp[0] << 8) + bp[1];
                value >>= shift[channel];
                if (++channel >= channels)
                    channel = 0;
                *bp++ = (unsigned char)(value >> 8);
                *bp++ = (unsigned char)(value & 0xff);
            }
            break;
        }
        }
    }
}
