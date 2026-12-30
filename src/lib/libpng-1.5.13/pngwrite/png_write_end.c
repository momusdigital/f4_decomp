#include "f4_common.h"

/* src: PDB 1.10.155 — libpng 1.5.13 png_write_end */

__declspec(noreturn) void png_error(void *png_ptr, const char *message);
void png_benign_error_2(void *png_ptr, const char *message);
void png_write_tIME(void *png_ptr, const void *mod_time);
void png_write_iTXt(void *png_ptr, int compression, const char *key,
    const char *lang, const char *lang_key, const char *text);
void png_write_zTXt(void *png_ptr, const char *key, const char *text,
    int compression, int method);
void png_write_tEXt(void *png_ptr, const char *key, const char *text, int dummy);
int png_handle_as_unknown(void *png_ptr, const unsigned char *name);
void png_write_chunk(void *png_ptr, const unsigned char *name,
    const unsigned char *data, size_t size);
void png_write_IEND(void *png_ptr);

struct png_struct_def
{
    unsigned char pad00[0x154];
    unsigned int mode;
    unsigned int flags;
    unsigned char pad15c[0x104];
    unsigned short num_palette;
    unsigned char pad262[2];
    int num_palette_max;
};

struct png_time
{
    unsigned short year, month, day, hour, minute, second;
};

struct png_text
{
    int compression;
    unsigned char pad04[4];
    char *key;
    char *text;
    unsigned char pad18[0x10];
    char *lang;
    char *lang_key;
};

struct png_unknown_chunk
{
    unsigned char name[8];
    unsigned char *data;
    size_t size;
    unsigned char location;
};

struct png_info
{
    unsigned char pad00[8];
    unsigned int valid;
    unsigned char pad0c[0x30];
    int num_text;
    unsigned char pad40[8];
    struct png_text *text;
    struct png_time mod_time;
    unsigned char pad5c[0x8c];
    struct png_unknown_chunk *unknown_chunks;
    int unknown_chunks_num;
};

typedef struct png_struct_def *png_structp;
typedef struct png_info *png_infop;

void png_write_end(png_structp png_ptr, png_infop info_ptr)
{
    if (png_ptr == NULL)
        return;

    if (!(png_ptr->mode & 4))
        png_error(png_ptr, "No IDATs written into file");

    if (png_ptr->num_palette_max > png_ptr->num_palette)
        png_benign_error_2(png_ptr, "Wrote palette index exceeding num_palette");

    if (info_ptr != NULL)
    {
        int i;

        if ((info_ptr->valid & 0x200) && !(png_ptr->mode & 0x200))
            png_write_tIME(png_ptr, &info_ptr->mod_time);

        for (i = 0; i < info_ptr->num_text; i++)
        {
            if (info_ptr->text[i].compression > 0)
            {
                png_write_iTXt(png_ptr, info_ptr->text[i].compression,
                    info_ptr->text[i].key, info_ptr->text[i].lang,
                    info_ptr->text[i].lang_key, info_ptr->text[i].text);
                info_ptr->text[i].compression = -3;
            }
            else if (info_ptr->text[i].compression >= 0)
            {
                png_write_zTXt(png_ptr, info_ptr->text[i].key,
                    info_ptr->text[i].text, 0, info_ptr->text[i].compression);
                info_ptr->text[i].compression = -2;
            }
            else if (info_ptr->text[i].compression == -1)
            {
                png_write_tEXt(png_ptr, info_ptr->text[i].key,
                    info_ptr->text[i].text, 0);
                info_ptr->text[i].compression = -3;
            }
        }

        if (info_ptr->unknown_chunks_num)
        {
            struct png_unknown_chunk *up;

            for (up = info_ptr->unknown_chunks;
                 up < info_ptr->unknown_chunks + info_ptr->unknown_chunks_num;
                 up++)
            {
                int keep = png_handle_as_unknown(png_ptr, up->name);
                if (keep != 1 && up->location && (up->location & 8) &&
                    ((up->name[3] & 0x20) || keep == 3 ||
                     (png_ptr->flags & 0x10000)))
                    png_write_chunk(png_ptr, up->name, up->data, up->size);
            }
        }
    }

    png_ptr->mode |= 8;
    png_write_IEND(png_ptr);
}
