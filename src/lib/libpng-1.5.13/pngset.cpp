// Functions of lib/libpng-1.5.13/pngset in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142466ad0
struct PngReadState;
struct PngPaletteEntry;
struct PngTextEntry;

// src: reasoned names from the PNG background color record.
struct PngColor {
    uint8_t index;
    uint16_t red;
    uint16_t green;
    uint16_t blue;
    uint16_t gray;
};

struct PngTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
};

struct PngSignificantBits {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t gray;
    uint8_t alpha;
};

// src: reasoned layout from the PNG metadata fields.
struct PngInfo {
    uint32_t width;
    uint32_t height;
    uint32_t valid;
    size_t rowBytes;
    PngPaletteEntry* palette;
    uint16_t paletteSize;
    uint16_t transparencyCount;
    uint8_t bitDepth;
    uint8_t colorType;
    uint8_t compressionType;
    uint8_t filterType;
    uint8_t interlaceType;
    uint8_t channels;
    uint8_t pixelDepth;
    uint8_t spareByte;
    uint32_t signatureFirstHalf;
    uint32_t signatureSecondHalf;
    float gamma;
    uint8_t srgbIntent;
    int textCount;
    int textCapacity;
    PngTextEntry* text;
    PngTime modificationTime;
    PngSignificantBits significantBits;
    uint8_t* transparencyAlpha;
    PngColor transparencyColor;
    PngColor background;
};

static_assert(offsetof(PngInfo, background) == 0x72, "PNG background field offset");

enum { kBackgroundValid = 0x20 };

// src: reasoned identification from the PNG background record and validity bit.
extern "C" void png_set_bKGD(PngReadState* png, PngInfo* info, PngColor* background)
{
    if (!png || !info) {
        return;
    }

    info->background = *background;
    info->valid |= kBackgroundValid;
}

// @f4 0x142466fc0
namespace ns_png_set_gAMA_fixed {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x28];
    int m34; // +0x34
};

void png_warning(void*, const char*, int);

void png_set_gAMA_fixed(void* apArg1, Object* apArg2, int apArg3, Tag)
{
    if (apArg1 != 0 && apArg2 != 0)
    {
        if (((unsigned int)(apArg3 - 0x10)) <= 0x2540be30)
        {
            apArg2->m34 = apArg3;
            apArg2->m8 |= 1;
            return;
        }
        png_warning(apArg1, "Out of range gamma value ignored", apArg3);
    }
}
}   // namespace ns_png_set_gAMA_fixed

// @f4 0x142467290
void png_set_oFFs(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x100);
    *reinterpret_cast<uint32_t*>(arg2 + 0x7c) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x84) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x80) = static_cast<uint32_t>(arg4);
    return;
}

// @f4 0x142467830
void png_set_pHYs(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x80);
    *reinterpret_cast<uint32_t*>(arg2 + 0x88) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint8_t*>(arg2 + 0x90) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    *reinterpret_cast<uint32_t*>(arg2 + 0x8c) = static_cast<uint32_t>(arg4);
    return;
}

// @f4 0x142467920
// name: libpng: caller is png_handle_sBIT (sBIT strings); valid |= PNG_INFO_sBIT

// src: reasoned name (copies a 5-byte value into a target's fields and sets a flag; null-guarded)
void png_set_sBIT(void* owner, void* target, const void* value)
{
    if (owner && target) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 0x58) = *reinterpret_cast<const uint32_t*>(value);
        *(static_cast<char*>(target) + 0x5c) = *(static_cast<const char*>(value) + 4);
        *reinterpret_cast<uint32_t*>(static_cast<char*>(target) + 8) |= 2;
    }
}

// @f4 0x142467940
void png_set_sRGB(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg1 == 0) {
        return;
    }
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x800);
    *reinterpret_cast<uint8_t*>(arg2 + 0x38) = static_cast<uint8_t>(arg3);
    return;
}

// @f4 0x142467960
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x28];
	unsigned int u34;
	unsigned char u38;
};

void png_set_cHRM_fixed(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

void png_set_sRGB_gAMA_and_cHRM(unsigned __int64 auiArg0, Arg1* apArg1, unsigned char auiArg2)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	apArg1->u8 = apArg1->u8 | 0x801;
	apArg1->u38 = (unsigned char)auiArg2;
	apArg1->u34 = 0xb18f;
	png_set_cHRM_fixed(auiArg0, apArg1, 0x7a26, 0x8084, 0xfa00, 0x80e8, 0x7530, 0xea60, 0x3a98, 0x1770);
	}
	}
}

// @f4 0x142467df0
namespace ns_png_set_tIME {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142467df0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_Ignoring_invalid_time_value[];
void png_warning(uint8_t*, uint8_t*);

void png_set_tIME(uint8_t* a0, uint8_t* a1, uint8_t* a2, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        if (((uint64_t)a1 != (uint64_t)0)) {
            if (((*(uint32_t*)(a0 + 0x154) & 0x200) == 0)) {
                if (((uint8_t)*(uint8_t*)(a2 + 0x2) != (uint8_t)0x0)) {
                    if (((uint8_t)*(uint8_t*)(a2 + 0x2) <= (uint8_t)0xc)) {
                        if (((uint8_t)*(uint8_t*)(a2 + 0x3) != (uint8_t)0x0)) {
                            if (((uint8_t)*(uint8_t*)(a2 + 0x3) <= (uint8_t)0x1f)) {
                                if ((*(uint8_t*)(a2 + 0x4) <= (uint8_t)0x17)) {
                                    if ((*(uint8_t*)(a2 + 0x5) <= (uint8_t)0x3b)) {
                                        if ((*(uint8_t*)(a2 + 0x6) <= (uint8_t)0x3c)) {
                                            t0 = *(uint64_t*)(a2);
                                            *(uint32_t*)(a1 + 0x8) = (*(uint32_t*)(a1 + 0x8) | 0x200);
                                            *(uint64_t*)(a1 + 0x50) = t0;
                                            return;
                                        } else {
                                            png_warning(a0, str_Ignoring_invalid_time_value);
                                            return;
                                        }
                                    } else {
                                        png_warning(a0, str_Ignoring_invalid_time_value);
                                        return;
                                    }
                                } else {
                                    png_warning(a0, str_Ignoring_invalid_time_value);
                                    return;
                                }
                            } else {
                                png_warning(a0, str_Ignoring_invalid_time_value);
                                return;
                            }
                        } else {
                            png_warning(a0, str_Ignoring_invalid_time_value);
                            return;
                        }
                    } else {
                        png_warning(a0, str_Ignoring_invalid_time_value);
                        return;
                    }
                } else {
                    png_warning(a0, str_Ignoring_invalid_time_value);
                    return;
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_png_set_tIME

// @f4 0x1424684b0
uint64_t png_free_data(uint64_t, uint64_t, uint32_t, uint32_t);

void png_set_rows(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x130);
            if (!(value261 == 0)) {
                if (!(value261 == arg3)) {
                    png_free_data(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40), 0);
                }
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x130) = arg3;
            if (!(arg3 == 0)) {
                *reinterpret_cast<uint32_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x8) | 0x8000);
            }
        }
    }
}

// @f4 0x142468510
namespace ns_png_set_compression_buffer_size {
// png_set_compression_buffer_size: png_set_compression_buffer_size (libpng): replaces the compression buffer,
// clamping the size to 0xFFFFFFFF with a warning, and resets the output stream state.
// src: libpng (string "Attempt to set buffer size beyond max ignored")

struct png_struct_def;

void png_free(png_struct_def* a_png, void* a_ptr);
void* png_malloc(png_struct_def* a_png, unsigned long long a_size);
void png_warning(png_struct_def* a_png, const char* a_message);

struct png_struct_def
{
    unsigned char pad000[0x168];
    unsigned int avail_in;
    unsigned char pad16c[0x4];
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned char pad17c[0x3c];
    unsigned char* zbuf;
    unsigned int zbuf_size;
};

void png_set_compression_buffer_size(png_struct_def* a_png, unsigned long long a_size)
{
    if (a_png == 0) {
        return;
    }
    png_free(a_png, a_png->zbuf);
    if (a_size > 0xffffffff) {
        png_warning(a_png, "Attempt to set buffer size beyond max ignored");
        a_png->zbuf_size = 0xffffffff;
        a_size = 0xffffffff;
    } else {
        a_png->zbuf_size = static_cast<unsigned int>(a_size);
    }
    a_png->zbuf = static_cast<unsigned char*>(png_malloc(a_png, a_size));
    a_png->next_out = a_png->zbuf;
    a_png->avail_out = 0;
    a_png->avail_in = 0;
}
}   // namespace ns_png_set_compression_buffer_size

// @f4 0x142468630
extern "C" void png_error(void* self, const char* message);
extern "C" int  png_set_text_2(void* self, void* a, void* b, uint32_t c);

// src: reasoned name
struct Self;

// src: reasoned name — reports when the store failed.
void png_set_text(Self* self, void* a, void* b, uint32_t c)
{
    if (png_set_text_2(self, a, b, c))
    {
        png_error(self, "Insufficient memory to store text");
        __debugbreak();
    }
}
