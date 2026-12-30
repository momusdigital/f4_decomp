// Functions of lib/libpng-1.5.13/pngrutil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14247ce20
namespace ns_png_handle_pHYs {
// src: reasoned (libpng pngrutil.c png_handle_pHYs, unnamed in the pack)
struct png_info_def {
    char pad0[8];
    unsigned int valid;
};
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
};
static unsigned int png_get_uint_32(const unsigned char* buf)
{
    return ((unsigned int)buf[0] << 24) + ((unsigned int)buf[1] << 16) + ((unsigned int)buf[2] << 8) + (unsigned int)buf[3];
}
extern "C" {
void png_error(png_struct_def* png_ptr, const char* message);
void png_warning(png_struct_def* png_ptr, const char* message);
int png_crc_finish(png_struct_def* png_ptr, unsigned int skip);
void png_read_data(png_struct_def* png_ptr, unsigned char* data, unsigned int length);
void png_calculate_crc(png_struct_def* png_ptr, const unsigned char* data, unsigned int length);
void png_set_pHYs(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int res_x, unsigned int res_y, int unit_type);

void png_handle_pHYs(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int length)
{
    unsigned char buf[9];
    if ((png_ptr->mode & 1) == 0) { png_error(png_ptr, "Missing IHDR before pHYs"); __assume(0); }
    else if (png_ptr->mode & 4) {
        png_warning(png_ptr, "Invalid pHYs after IDAT");
        png_crc_finish(png_ptr, length);
        return;
    }
    else if (info_ptr != 0 && (info_ptr->valid & 0x80)) {
        png_warning(png_ptr, "Duplicate pHYs chunk");
        png_crc_finish(png_ptr, length);
        return;
    }
    if (length != 9) {
        png_warning(png_ptr, "Incorrect pHYs chunk length");
        png_crc_finish(png_ptr, length);
        return;
    }
    png_read_data(png_ptr, buf, 9);
    png_calculate_crc(png_ptr, buf, 9);
    if (png_crc_finish(png_ptr, 0))
        return;
    unsigned int res_x = png_get_uint_32(buf);
    unsigned int res_y = png_get_uint_32(buf + 4);
    int unit_type = buf[8];
    png_set_pHYs(png_ptr, info_ptr, res_x, res_y, unit_type);
}
}
}   // namespace ns_png_handle_pHYs

// @f4 0x14247d690
namespace ns_png_handle_tIME {
// src: reasoned (libpng pngrutil.c png_handle_tIME, unnamed in the pack)
struct png_info_def {
    unsigned int pad0;
    unsigned int pad1;
    unsigned int valid;
};
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
};
struct png_time_def {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
};
extern "C" {
void png_error(png_struct_def* png_ptr, const char* message);
void png_warning(png_struct_def* png_ptr, const char* message);
void png_read_data(png_struct_def* png_ptr, unsigned char* buf, unsigned int length);
int png_calculate_crc(png_struct_def* png_ptr, const unsigned char* buf, unsigned int length);
int png_crc_finish(png_struct_def* png_ptr, unsigned int skip);
void png_set_tIME(png_struct_def* png_ptr, png_info_def* info_ptr, png_time_def* mod_time);

// src: PC_PDB_2019 0x14247d690
void png_handle_tIME(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int length)
{
    unsigned char buf[7];
    png_time_def mod_time;
    if ((png_ptr->mode & 1) == 0) {
        png_error(png_ptr, "Out of place tIME chunk");
        __assume(0);
    }
    if (info_ptr != 0 && (info_ptr->valid & 0x200)) {
        png_warning(png_ptr, "Duplicate tIME chunk");
        png_crc_finish(png_ptr, length);
        return;
    }
    if (png_ptr->mode & 4)
        png_ptr->mode |= 8;
    if (length != 7) {
        png_warning(png_ptr, "Incorrect tIME chunk length");
        png_crc_finish(png_ptr, length);
        return;
    }
    png_read_data(png_ptr, buf, 7);
    png_calculate_crc(png_ptr, buf, 7);
    if (png_crc_finish(png_ptr, 0))
        return;
    mod_time.second = buf[6];
    mod_time.minute = buf[5];
    mod_time.hour = buf[4];
    mod_time.day = buf[3];
    mod_time.month = buf[2];
    mod_time.year = (unsigned short)((buf[0] << 8) + buf[1]);
    png_set_tIME(png_ptr, info_ptr, &mod_time);
}
}
}   // namespace ns_png_handle_tIME
