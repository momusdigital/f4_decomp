#include "f4_common.h"
#include "enums/CALENDAR_MONTH.h"

void png_warning(void *png_ptr, const char *message);
void png_write_chunk_header(void *png_ptr, unsigned int name, unsigned int length);
void png_write_data(void *png_ptr, const unsigned char *data, size_t length);
void png_calculate_crc(void *png_ptr, const unsigned char *data, unsigned int length);

struct png_time
{
    unsigned short year;
    unsigned char month, day, hour, minute, second;
};

struct png_struct_def
{
    unsigned char pad00[0x254];
    unsigned int crc;
    unsigned char pad258[0x258];
    unsigned int io_state;
};

typedef struct png_struct_def *png_structp;

static void png_save_uint_16(unsigned char *buf, unsigned int i)
{
    buf[0] = (unsigned char)(i >> 8);
    buf[1] = (unsigned char)i;
}

// src: PDB 1.10.155 - libpng 1.5.13 png_write_tIME
void png_write_tIME(png_structp png_ptr, const struct png_time *mod_time)
{
    unsigned char buf[7];
    unsigned char crc_buf[4];
    unsigned int crc;

    if (mod_time->month > MONTH_DECEMBER || mod_time->month < MONTH_JANUARY ||
        mod_time->day > 31 || mod_time->day < 1 ||
        mod_time->hour > 23 || mod_time->second > 60)
    {
        png_warning(png_ptr, "Invalid time specified for tIME chunk");
        return;
    }

    png_save_uint_16(buf, mod_time->year);
    buf[2] = mod_time->month;
    buf[3] = mod_time->day;
    buf[4] = mod_time->hour;
    buf[5] = mod_time->minute;
    buf[6] = mod_time->second;

    if (png_ptr == NULL)
        return;

    png_write_chunk_header(png_ptr, 0x74494d45U, 7);
    png_write_data(png_ptr, buf, 7);
    png_calculate_crc(png_ptr, buf, 7);

    png_ptr->io_state = 0x82;
    crc = png_ptr->crc;
    crc_buf[0] = (unsigned char)(crc >> 24);
    crc_buf[1] = (unsigned char)(crc >> 16);
    crc_buf[2] = (unsigned char)(crc >> 8);
    crc_buf[3] = (unsigned char)crc;
    png_write_data(png_ptr, crc_buf, 4);
}
