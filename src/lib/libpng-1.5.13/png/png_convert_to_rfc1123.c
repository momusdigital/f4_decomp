#include "enums/CALENDAR_MONTH.h"
/* libpng 1.5.13 png.c: png_convert_to_rfc1123 */
typedef unsigned short png_uint_16;
typedef unsigned int png_uint_32;
typedef unsigned long long png_alloc_size_t;
typedef char *png_charp;
typedef const char *png_const_charp;
typedef unsigned char png_byte;
#define NULL 0

typedef struct png_s png_struct;
typedef png_struct *png_structp;

struct png_s {
  char pad000[0x3d8];
  char time_buffer[29];       /* 0x3d8 */
};

typedef struct png_time_s {
  png_uint_16 year;           /* 0 */
  png_byte month;             /* 2 */
  png_byte day;               /* 3 */
  png_byte hour;              /* 4 */
  png_byte minute;            /* 5 */
  png_byte second;            /* 6 */
} png_time;

typedef const png_time *png_const_timep;

#ifdef __cplusplus
extern "C" {
#endif
extern size_t png_safecat(png_charp, size_t, size_t, png_const_charp);
extern png_charp png_format_number(png_const_charp, png_charp, int,
    png_alloc_size_t);
extern void png_warning(png_structp, png_const_charp);
extern const char str_Jan[48];
#ifdef __cplusplus
}
#endif

#define PNG_NUMBER_FORMAT_u   1
#define PNG_NUMBER_FORMAT_02u 2

#ifdef __cplusplus
extern "C"
#endif
png_const_charp png_convert_to_rfc1123(png_structp png_ptr,
    png_const_timep ptime)
{
   if (png_ptr == NULL)
      return (NULL);

   if (ptime->year > 9999 /* RFC1123 limitation */ ||
       ptime->month == MONTH_NONE    ||  ptime->month > MONTH_DECEMBER  ||
       ptime->day   == 0    ||  ptime->day   > 31  ||
       ptime->hour  > 23    ||  ptime->minute > 59 ||
       ptime->second > 60)
   {
      png_warning(png_ptr, "Ignoring invalid time value");
      return (NULL);
   }

   {
      size_t pos = 0;
      char number_buf[5];

      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, png_format_number(number_buf, number_buf + sizeof number_buf,
            PNG_NUMBER_FORMAT_u, (unsigned)ptime->day));
      if (pos < (sizeof png_ptr->time_buffer)-1)
         png_ptr->time_buffer[pos++] = ' ';
      {
         long long month = (int)ptime->month - 1;
         pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
            pos, str_Jan + month * 4);
      }
      if (pos < (sizeof png_ptr->time_buffer)-1)
         png_ptr->time_buffer[pos++] = ' ';
      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, png_format_number(number_buf, number_buf + sizeof number_buf,
            PNG_NUMBER_FORMAT_u, ptime->year));
      if (pos < (sizeof png_ptr->time_buffer)-1)
         png_ptr->time_buffer[pos++] = ' ';
      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, png_format_number(number_buf, number_buf + sizeof number_buf,
            PNG_NUMBER_FORMAT_02u, (unsigned)ptime->hour));
      if (pos < (sizeof png_ptr->time_buffer)-1)
         png_ptr->time_buffer[pos++] = ':';
      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, png_format_number(number_buf, number_buf + sizeof number_buf,
            PNG_NUMBER_FORMAT_02u, (unsigned)ptime->minute));
      if (pos < (sizeof png_ptr->time_buffer)-1)
         png_ptr->time_buffer[pos++] = ':';
      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, png_format_number(number_buf, number_buf + sizeof number_buf,
            PNG_NUMBER_FORMAT_02u, (unsigned)ptime->second));
      pos = png_safecat(png_ptr->time_buffer, sizeof png_ptr->time_buffer,
         pos, " +0000");
   }

   return png_ptr->time_buffer;
}
