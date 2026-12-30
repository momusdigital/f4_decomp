// src: libpng 1.5.13 pngset.c png_set_sCAL_fixed (with its companion png_set_sCAL_s in the same unit)
typedef struct png_struct_def png_struct;
typedef struct png_info_def png_info;
typedef unsigned __int64 png_size_t;

struct png_info_def {
    unsigned int valid;
    unsigned int free_me;
    char *scal_s_width;
    char *scal_s_height;
    unsigned char scal_unit;
};

void png_warning(png_struct *png_ptr, const char *message);
void png_error(png_struct *png_ptr, const char *message);
void *png_malloc_warn(png_struct *png_ptr, png_size_t size);
void png_free(png_struct *png_ptr, void *ptr);
int png_check_fp_string(const char *string, png_size_t size);
png_size_t strlen(const char *s);
void *memcpy(void *d, const void *s, png_size_t n);
void png_ascii_from_fixed(png_struct *png_ptr, char *ascii, unsigned __int64 size, int fp);

void png_set_sCAL_s(png_struct *png_ptr, png_info *info_ptr, int unit, const char *swidth, const char *sheight)
{
    png_size_t lengthw = 0, lengthh = 0;
    if (png_ptr == 0 || info_ptr == 0)
        return;
    if (unit != 1 && unit != 2)
        png_error(png_ptr, "Invalid sCAL unit");
    if (swidth == 0 || (lengthw = strlen(swidth)) == 0 || swidth[0] == 45 || !png_check_fp_string(swidth, lengthw))
        png_error(png_ptr, "Invalid sCAL width");
    if (sheight == 0 || (lengthh = strlen(sheight)) == 0 || sheight[0] == 45 || !png_check_fp_string(sheight, lengthh))
        png_error(png_ptr, "Invalid sCAL height");
    info_ptr->scal_unit = (unsigned char)unit;
    ++lengthw;
    info_ptr->scal_s_width = png_malloc_warn(png_ptr, lengthw);
    if (info_ptr->scal_s_width == 0) {
        png_warning(png_ptr, "Memory allocation failed while processing sCAL");
        return;
    }
    memcpy(info_ptr->scal_s_width, swidth, lengthw);
    ++lengthh;
    info_ptr->scal_s_height = png_malloc_warn(png_ptr, lengthh);
    if (info_ptr->scal_s_height == 0) {
        png_free(png_ptr, info_ptr->scal_s_width);
        info_ptr->scal_s_width = 0;
        png_warning(png_ptr, "Memory allocation failed while processing sCAL");
        return;
    }
    memcpy(info_ptr->scal_s_height, sheight, lengthh);
    info_ptr->valid |= 0x4000;
    info_ptr->free_me |= 0x2000;
}

void png_set_sCAL_fixed(png_struct *png_ptr, png_info *info_ptr, int unit, int width, int height)
{
    if (width <= 0)
        png_warning(png_ptr, "Invalid sCAL width ignored");
    else if (height <= 0)
        png_warning(png_ptr, "Invalid sCAL height ignored");
    else
    {
        char text[18];
        char data[18];
        png_ascii_from_fixed(png_ptr, text, sizeof text, width);
        png_ascii_from_fixed(png_ptr, data, sizeof data, height);
        png_set_sCAL_s(png_ptr, info_ptr, unit, text, data);
    }
}
