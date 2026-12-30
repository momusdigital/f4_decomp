// Functions of lib/libpng-1.5.13/pngwrite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245d0e0
namespace ns_png_write_info_before_PLTE {
extern const char str_MNG_features_are_not_allowed_in_a_PNG_da[];
extern const char str_Writing_zero_length_unknown_chunk[];

struct PngStruct
{
    char pad0[0x154];
    unsigned int mode;
    unsigned int flags;
    char pad15c[0x428 - 0x15c];
    int mngFeaturesPermitted;
};

struct PngColor8
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
};

struct PngUnknownChunk
{
    unsigned char name[5];
    char pad5[3];
    const unsigned char* data;
    unsigned __int64 size;
    unsigned char location;
    char pad19[7];
};

struct PngInfo
{
    unsigned int width;
    unsigned int height;
    unsigned int valid;
    char pad0c[0x24 - 0x0c];
    unsigned char bitDepth;
    unsigned char colorType;
    unsigned char compressionType;
    unsigned char filterType;
    unsigned char interlaceType;
    char pad29[0x34 - 0x29];
    unsigned int gamma;
    unsigned char srgbIntent;
    char pad39[0x58 - 0x39];
    PngColor8 sigBit;
    char pad5c[0xa0 - 0x5c];
    unsigned int xWhite;
    unsigned int yWhite;
    unsigned int xRed;
    unsigned int yRed;
    unsigned int xGreen;
    unsigned int yGreen;
    unsigned int xBlue;
    unsigned int yBlue;
    char padc0[0xe8 - 0xc0];
    PngUnknownChunk* unknownChunks;
    int unknownChunksNum;
    char padf4[0xf8 - 0xf4];
    const char* iccpName;
    const unsigned char* iccpProfile;
    unsigned int iccpProfileLen;
};

extern "C" void png_write_sig(PngStruct* png_ptr);
extern "C" void png_warning(PngStruct* png_ptr, const char* message);
extern "C" void png_write_IHDR(PngStruct* png_ptr, unsigned int width, unsigned int height,
    int bitDepth, int colorType, int compressionType, int filterType, int interlaceType);
extern "C" void png_write_gAMA_fixed(PngStruct* png_ptr, unsigned int gamma);
extern "C" void png_write_sRGB(PngStruct* png_ptr, int intent);
extern "C" void png_write_iCCP(PngStruct* png_ptr, const char* name, unsigned int compressionType,
    const unsigned char* profile, int profileLen);
extern "C" void png_write_sBIT(PngStruct* png_ptr, const PngColor8* sigBit, int colorType);
extern "C" void png_write_cHRM_fixed(PngStruct* png_ptr, unsigned int xWhite, unsigned int yWhite,
    unsigned int xRed, unsigned int yRed, unsigned int xGreen, unsigned int yGreen,
    unsigned int xBlue, unsigned int yBlue);
extern "C" int png_handle_as_unknown(PngStruct* png_ptr, const unsigned char* name);
extern "C" void png_write_chunk(PngStruct* png_ptr, const unsigned char* name,
    const unsigned char* data, unsigned __int64 size);

void png_write_info_before_PLTE(PngStruct* png_ptr, PngInfo* info_ptr) // png_write_info_before_PLTE // src: PDB 1.10.155
{
    if (png_ptr == nullptr || info_ptr == nullptr)
        return;

    const unsigned int& keepUnsafe = png_ptr->flags;

    if ((png_ptr->mode & 0x400u) == 0)
    {
        png_write_sig(png_ptr);

        if ((png_ptr->mode & 0x1000u) != 0 && png_ptr->mngFeaturesPermitted != 0)
        {
            png_warning(png_ptr, str_MNG_features_are_not_allowed_in_a_PNG_da);
            png_ptr->mngFeaturesPermitted = 0;
        }

        png_write_IHDR(png_ptr, info_ptr->width, info_ptr->height, info_ptr->bitDepth,
            info_ptr->colorType, info_ptr->compressionType, info_ptr->filterType,
            info_ptr->interlaceType);

        if ((info_ptr->valid & 0x1u) != 0)
            png_write_gAMA_fixed(png_ptr, info_ptr->gamma);

        if ((info_ptr->valid & 0x800u) != 0)
            png_write_sRGB(png_ptr, (int)info_ptr->srgbIntent);

        if ((info_ptr->valid & 0x1000u) != 0)
            png_write_iCCP(png_ptr, info_ptr->iccpName, 0, info_ptr->iccpProfile,
                (int)info_ptr->iccpProfileLen);

        if ((info_ptr->valid & 0x2u) != 0)
            png_write_sBIT(png_ptr, &info_ptr->sigBit, info_ptr->colorType);

        if ((info_ptr->valid & 0x4u) != 0)
            png_write_cHRM_fixed(png_ptr, info_ptr->xWhite, info_ptr->yWhite, info_ptr->xRed,
                info_ptr->yRed, info_ptr->xGreen, info_ptr->yGreen, info_ptr->xBlue,
                info_ptr->yBlue);

        if (info_ptr->unknownChunksNum != 0)
        {
            PngUnknownChunk* up;

            for (up = info_ptr->unknownChunks;
                 up < info_ptr->unknownChunks + info_ptr->unknownChunksNum;
                 ++up)
            {
                int keep = png_handle_as_unknown(png_ptr, up->name);

                if (keep != 1 &&
                    up->location != 0 &&
                    (up->location & 0x2u) == 0 &&
                    (up->location & 0x4u) == 0 &&
                    (up->location & 0x8u) == 0 &&
                    ((up->name[3] & 0x20u) != 0 || keep == 3 ||
                     (keepUnsafe & 0x10000u) != 0))
                {
                    if (up->size == 0)
                        png_warning(png_ptr, str_Writing_zero_length_unknown_chunk);

                    png_write_chunk(png_ptr, up->name, up->data, up->size);
                }
            }
        }

        png_ptr->mode |= 0x400u;
    }
}
}   // namespace ns_png_write_info_before_PLTE

// @f4 0x14245d8b0
// The C runtime's broken-down time and its UTC conversion (declared here: <time.h> marks it deprecated).
struct tm
{
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
};

extern "C" tm* _gmtime64(const int64_t* a_time);

// Fills a compact UTC date-time (year, month 1-12, day, hour, minute, second) from a 64-bit time value.

struct DateTime
{
	uint16_t year;   // 00
	uint8_t month;   // 02
	uint8_t day;     // 03
	uint8_t hour;    // 04
	uint8_t minute;  // 05
	uint8_t second;  // 06
};

void png_convert_from_time_t(DateTime* a_out, int64_t a_time)
{
	tm* utc = _gmtime64(&a_time);
	a_out->year = (uint16_t)(utc->tm_year + 1900);
	a_out->month = (uint8_t)(utc->tm_mon + 1);
	a_out->day = (uint8_t)utc->tm_mday;
	a_out->hour = (uint8_t)utc->tm_hour;
	a_out->minute = (uint8_t)utc->tm_min;
	a_out->second = (uint8_t)utc->tm_sec;
}

// @f4 0x14245dc80
namespace ns_png_set_filter {
struct PngState {
    uint8_t padding_0[0x200];
    size_t rowBytes;
    uint8_t padding_208[0x10];
    uint8_t* previousRow;
    uint8_t* currentRow;
    uint8_t* subRow;
    uint8_t* upRow;
    uint8_t* averageRow;
    uint8_t* paethRow;
    uint8_t padding_248[0x26];
    uint8_t filterMask;
    uint8_t padding_26f[0x1b9];
    uint32_t mngFeatures;
};

void png_warning(PngState* state, const char* message);
__declspec(noreturn) void png_error(PngState* state, const char* message);
uint8_t* png_malloc(PngState* state, size_t size);

void png_set_filter(PngState* state, int method, int filters)
{
    if (state == 0)
        return;
    if ((state->mngFeatures & 4) != 0 && method == 0x40)
        method = 0;
    if (method != 0)
        png_error(state, "Unknown custom filter method");
    switch (static_cast<uint8_t>(filters)) {
    case 5:
    case 6:
    case 7:
        png_warning(state, "Unknown row filter for method 0");
    case 0:
        state->filterMask = 8;
        break;
    case 1:
        state->filterMask = 0x10;
        break;
    case 2:
        state->filterMask = 0x20;
        break;
    case 3:
        state->filterMask = 0x40;
        break;
    case 4:
        state->filterMask = 0x80;
        break;
    default:
        state->filterMask = static_cast<uint8_t>(filters);
        break;
    }
    if (state->currentRow != 0) {
        if ((state->filterMask & 0x10) != 0 && state->subRow == 0) {
            state->subRow = png_malloc(state, state->rowBytes + 1);
            state->subRow[0] = 1;
        }
        if ((state->filterMask & 0x20) != 0 && state->upRow == 0) {
            if (state->previousRow == 0) {
                png_warning(state, "Can't add Up filter after starting");
                state->filterMask &= 0xdf;
            } else {
                state->upRow = png_malloc(state, state->rowBytes + 1);
                state->upRow[0] = 2;
            }
        }
        if ((state->filterMask & 0x40) != 0 && state->averageRow == 0) {
            if (state->previousRow == 0) {
                png_warning(state, "Can't add Average filter after starting");
                state->filterMask &= 0xbf;
            } else {
                state->averageRow = png_malloc(state, state->rowBytes + 1);
                state->averageRow[0] = 3;
            }
        }
        if ((state->filterMask & 0x80) != 0 && state->paethRow == 0) {
            if (state->previousRow == 0) {
                png_warning(state, "Can't add Paeth filter after starting");
                state->filterMask &= 0x7f;
            } else {
                state->paethRow = png_malloc(state, state->rowBytes + 1);
                state->paethRow[0] = 4;
            }
        }
        if (state->filterMask == 0)
            state->filterMask = 8;
    }
}
}   // namespace ns_png_set_filter

// @f4 0x14245de80
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x3a8];
    uint8_t m3a8;
    uint8_t m3a8_hi; // +0x3a8
    uint8_t pad3aa[0x6];
    void* m3b0; // +0x3b0
    void* m3b8; // +0x3b8
    void* m3c0; // +0x3c0
};

void png_free(Object*, void*);

void png_reset_filter_heuristics(Object* apArg1, Tag)
{
    void* value = apArg1->m3b0;
    apArg1->m3a8 = 0x1; apArg1->m3a8_hi = 0x0;
    if (value != 0)
    {
        apArg1->m3b0 = 0;
        png_free(apArg1, value);
    }
    if (apArg1->m3b8 != 0)
    {
        void* value2 = apArg1->m3b8;
        apArg1->m3b8 = 0;
        png_free(apArg1, value2);
    }
    if (apArg1->m3c0 != 0)
    {
        void* value3 = apArg1->m3c0;
        apArg1->m3c0 = 0;
        png_free(apArg1, value3);
    }
}

// @f4 0x14245e660
uint8_t png_warning(int64_t, char *);

void png_set_compression_window_bits(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    png_warning(a1,v1);
LAB:
    if (a2 == 8) {
        png_warning(a1,"Compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 8;
    *(int *)(a1 + 0x1d0) = a2;
    return;
}

// @f4 0x14245e6d0
extern "C" void png_warning(void* self, const char* message);

extern "C" void png_set_compression_method(void* self, uint32_t method)
{
    if (self == nullptr) {
        return;
    }
    if (method != 8) {
        png_warning(self, "Only compression method 8 is supported by PNG");
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x10;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1CC) = method;
}

// @f4 0x14245e770
uint8_t png_warning(int64_t, char *);

void png_set_text_compression_window_bits(int64_t a1,int a2)
{
    char *v1;

    if (a1 == 0) {
        return;
    }
    if (!(a2 <= 0xf)) {
        v1 = "Only compression windows <= 32k supported by PNG";
    }
    else {
        if (8 <= a2) goto LAB;
        v1 = "Only compression windows >= 256 supported by PNG";
    }
    png_warning(a1,v1);
LAB:
    if (a2 == 8) {
        png_warning(a1,"Text compression window is being reset to 512");
        a2 = 9;
    }
    *(uint32_t *)(a1 + 0x158) = *(uint32_t *)(a1 + 0x158) | 0x8000000;
    *(int *)(a1 + 0x1e4) = a2;
    return;
}

// @f4 0x14245e7e0
namespace ns_png_set_text_compression_method {
typedef struct png_struct png_struct;

// png_warning(stream, message) // src: HINTS.txt call graph
extern void png_warning(png_struct *png_ptr, const char *message);
extern const char str_Only_compression_method_8_is_supported_b[];  // "Only compression method 8 is supported by PNG"

// png_set_text_compression_method: sets the compression method on a PNG stream. Only method 8
// (deflate) is valid; anything else goes through png_warning first.
// src: reasoned
void png_set_text_compression_method(png_struct *png_ptr, int compression_method)
{
    if (png_ptr == nullptr) {
        return;
    }

    if (compression_method != 8) {
        png_warning(png_ptr, str_Only_compression_method_8_is_supported_b);
    }

    *(uint32_t *)((uint8_t *)png_ptr + 0x158) |= 0x10000000u;
    *(uint32_t *)((uint8_t *)png_ptr + 0x1e0) = (uint32_t)compression_method;
}
}   // namespace ns_png_set_text_compression_method

// @f4 0x14245f220
extern "C" void png_write_info(void* self);
extern "C" void png_set_invert_mono(void* self);
extern "C" void png_set_shift(void* self, void* arg);
extern "C" void png_set_packing(void* self);
extern "C" void png_set_swap_alpha(void* self);
extern "C" void png_set_filler(void* self, uint32_t a, uint32_t b);
extern "C" void png_set_bgr(void* self);
extern "C" void png_set_swap(void* self);
extern "C" void png_set_packswap(void* self);
extern "C" void png_set_invert_alpha(void* self);
extern "C" void png_write_image(void* self, void* arg);
extern "C" void png_write_end(void* self, void* arg);

struct Cls {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t unk0c[0x4c];
    uint8_t unk58[0xd8];
    void* unk130;
};

extern "C" void png_write_png(Cls* self, Cls* other, uint32_t flags)
{
    if (self == nullptr) {
        return;
    }
    if (other == nullptr) {
        return;
    }
    png_write_info(self);
    if (flags & 0x20U) {
        png_set_invert_mono(self);
    }
    if ((flags & 0x40U) && (other->flags & 2U)) {
        png_set_shift(self, &other->unk58);
    }
    if (flags & 4U) {
        png_set_packing(self);
    }
    if (flags & 0x100U) {
        png_set_swap_alpha(self);
    }
    if (flags & 0x1000U) {
        png_set_filler(self, 0, 1);
    } else if (flags & 0x800U) {
        png_set_filler(self, 0, 0);
    }
    if (flags & 0x80U) {
        png_set_bgr(self);
    }
    if (flags & 0x200U) {
        png_set_swap(self);
    }
    if (flags & 8U) {
        png_set_packswap(self);
    }
    if (flags & 0x400U) {
        png_set_invert_alpha(self);
    }
    if (other->flags & 0x8000U) {
        png_write_image(self, other->unk130);
    }
    png_write_end(self, other);
}
