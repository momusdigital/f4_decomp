#include "f4_common.h"

extern const char str_0123456789ABCDEF_2[];

// src: PDB 1.10.155 - libpng 1.5.13 png_format_number
char* png_format_number(const char* start, char* end, int format, size_t number)
{
    int count = 0;    // number of characters written
    int mincount = 1; // minimum number required
    int output = 0;   // a digit has been output (fixed format)

    *--end = '\0';

    while (end > start && (number != 0 || count < mincount))
    {
        switch (format)
        {
        case 5: // fixed
            mincount = 5;
            if (output || number % 10 != 0)
            {
                *--end = str_0123456789ABCDEF_2[number % 10];
                output = 1;
            }
            number /= 10;
            break;

        case 2: // 02u
            mincount = 2;
            /* fall through */

        case 1: // u
            *--end = str_0123456789ABCDEF_2[number % 10];
            number /= 10;
            break;

        case 4: // 02x
            mincount = 2;
            /* fall through */

        case 3: // x
            *--end = str_0123456789ABCDEF_2[number & 0xf];
            number >>= 4;
            break;

        default:
            number = 0;
            break;
        }

        ++count;

        if (format == 5)
            if (count == 5)
                if (end > start)
                {
                    if (output)
                        *--end = '.';
                    else if (number == 0)
                        *--end = '0';
                }
    }

    return end;
}
