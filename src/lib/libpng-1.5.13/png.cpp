// Functions of lib/libpng-1.5.13/png in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdint.h>

// @f4 0x142458a20
void png_error(void*, const char*);

void png_set_sig_bytes(void* aThis, int aByteCount)
{
    if (aThis != 0)
    {
        if (aByteCount > 8)
        {
            png_error(aThis, "Too many bytes for PNG signature");
            __assume(0);
        }
        uint8_t value = (uint8_t)aByteCount;
        if (aByteCount < 0)
            value = 0;
        *(uint8_t*)((uint8_t*)aThis + 0x275) = value;
    }
}

// @f4 0x142458af0
namespace ns_png_zalloc {
extern "C" void png_warning(void* self, const char* msg);
extern "C" void* png_malloc(void* self, uint64_t size);
extern "C" const char str_Potential_overflow_in_png_zalloc[];

struct Cls {
    uint8_t unk00[0x158];
    uint32_t unk158;
};

extern "C" void* png_zalloc(Cls* self, uint32_t count, uint32_t itemSize)
{
    uint32_t saved = self->unk158;
    uint32_t maxCount = 0xFFFFFFFFU / itemSize;
    if (count > maxCount) {
        png_warning(self, str_Potential_overflow_in_png_zalloc);
        return nullptr;
    }
    self->unk158 = saved | 0x100000U;
    void* result = png_malloc(self, (uint64_t)count * itemSize);
    self->unk158 = saved;
    return result;
}
}   // namespace ns_png_zalloc

// @f4 0x142458b60
void png_free();

void png_zfree(void)
{
    png_free();
    return;
}

// @f4 0x142458b70
namespace ns_png_reset_crc {
struct Obj { uint8_t unknown0[0x254]; uint32_t f254; };
int crc32_2(int a, int b, int c);
// Stores the queried default into the field.
void png_reset_crc(Obj* self)
{
    self->f254 = crc32_2(0, 0, 0);
}
}   // namespace ns_png_reset_crc

// @f4 0x142458c50
namespace ns_png_info_init_3 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142458c50 (declaration types; members are read and written at byte offsets)

uint64_t png_create_struct(uint32_t);
void png_destroy_struct(uint64_t);
void memset_2(uint64_t, uint32_t, uint32_t);

void png_info_init_3(uint8_t* a0, uint64_t a1, Tag)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        if ((a1 < (uint64_t)0x138)) {
            png_destroy_struct(t0);
            r1 = png_create_struct(2);
            *(uint64_t*)(a0) = r1;
            v0 = r1;
        } else {
            v0 = t0;
        }
        memset_2(v0, 0, 0x138);
    }
}
}   // namespace ns_png_info_init_3

// @f4 0x142458ca0
namespace ns_png_data_freer {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
};

void png_warning(void*, const char*, int, int);

void png_data_freer(void* apArg1, Object* apArg2, int apArg3, int apArg4, Tag)
{
    if (apArg1 != 0 && apArg2 != 0)
    {
        if (apArg3 == 1)
        {
            apArg2->me4 |= apArg4;
            return;
        }
        if (apArg3 == 2)
        {
            apArg2->me4 &= ~apArg4;
            return;
        }
        png_warning(apArg1, "Unknown freer parameter in png_data_freer", apArg3, apArg4);
    }
}
}   // namespace ns_png_data_freer

// @f4 0x1424591e0
namespace ns_png_get_io_ptr {
struct Obj
{
    char pad00[0x130];
    void* field130;     // 0x130
};

void* png_get_io_ptr(Obj* self)
{
    if (!self)
        return 0;
    return self->field130;
}
}   // namespace ns_png_get_io_ptr

// @f4 0x1424591f0
struct png_init_io_Object
{
    uint8_t unk000[0x130];
    void*   value; // 0x130
};

// Reasoned: sets the value at 0x130 when there is an object.
void png_init_io(png_init_io_Object* object, void* value)
{
    if (object)
        object->value = value;
}

// @f4 0x1424599c0
int png_check_fp_number(void* buffer, uint64_t bufferSize, uint32_t* outValue, uint64_t* outIndex);

uint32_t png_check_fp_string(uint8_t* buffer, uint64_t bufferSize)
{
    uint32_t value = 0;
    uint64_t index = 0;

    if (png_check_fp_number(buffer, bufferSize, &value, &index))
    {
        if (index == bufferSize || buffer[index] == 0)
            return value;
    }

    return 0;
}

// @f4 0x14245a270
// png_muldiv: safe multiply-then-divide with overflow check // src: PDB 1.10.155

extern double floor_2(double a);

int png_muldiv(int *result, int a, int b, int c)
{
    if (c != 0)
    {
        if (a == 0 || b == 0)
        {
            *result = 0;
            return 1;
        }
        double v = floor_2((double)a * (double)b / (double)c + 0.5);
        if (v <= 2147483647.0 && v >= -2147483648.0)
        {
            *result = (int)v;
            return 1;
        }
    }
    return 0;
}

// @f4 0x14245a300
namespace ns_png_muldiv_warn {
uint8_t png_warning(uint64_t, char *);

int png_muldiv_warn(uint64_t a1,int a2,int a3,int a4)
{
    double v1;

    if (a4 != 0) {
        if (a2 == 0) {
            return 0;
        }
        if (a3 == 0) {
            return 0;
        }
        v1 = (double)floor(((double)a2 * (double)a3) / (double)a4 + 0.5) ;
        if ((v1 <= 2147483647.0) && (-2147483648.0 <= v1)) {
            return (int)v1;
        }
    }
    png_warning(a1,"fixed point overflow ignored");
    return 0;
}
}   // namespace ns_png_muldiv_warn

// @f4 0x14245a3d0
namespace ns_png_product2 {
extern "C" double floor_2(double x);
extern "C" double real_3ee4f8b588e368f1;
extern "C" double real_3fe0000000000000;
extern "C" double real_41dfffffffc00000;
extern "C" double real_c1e0000000000000;

extern "C" int png_product2(int a, int b)
{
    double d = static_cast<double>(a) * real_3ee4f8b588e368f1 * static_cast<double>(b) + real_3fe0000000000000;
    d = floor_2(d);
    if (real_41dfffffffc00000 >= d && d >= real_c1e0000000000000) {
        return static_cast<int>(d);
    }
    return 0;
}
}   // namespace ns_png_product2

// @f4 0x14245a430
namespace ns_png_reciprocal2 {
extern "C" double __cdecl floor(double);

int png_reciprocal2(int a, int b)
{
    double v = floor(1000000000000000.0 / a / b + 0.5);
    if (v <= 2147483647.0 && v >= -2147483648.0)
        return (int)v;
    return 0;
}
}   // namespace ns_png_reciprocal2

// @f4 0x14245a6a0
// png_gamma_significant: 1 when the value lies outside the range 95000..105000.

unsigned int png_gamma_significant(unsigned int a_value)
{
    return a_value - 95000 > 10000;
}

// @f4 0x14245ad30
namespace ns_png_build_gamma_table {
struct png_color_8 // src: libpng public type
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
    unsigned char alpha;
};

struct png_struct_def // src: libpng PNG state and gamma table layout
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint32_t unknown158;
    uint32_t transformations;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t unknown1C0;
    uint64_t unknown1C8;
    uint64_t unknown1D0;
    uint64_t unknown1D8;
    uint64_t unknown1E0;
    uint64_t unknown1E8;
    uint64_t unknown1F0;
    uint64_t unknown1F8;
    uint64_t unknown200;
    uint64_t unknown208;
    uint64_t unknown210;
    uint64_t unknown218;
    uint64_t unknown220;
    uint64_t unknown228;
    uint64_t unknown230;
    uint64_t unknown238;
    uint64_t unknown240;
    uint64_t unknown248;
    uint64_t unknown250;
    uint64_t unknown258;
    uint64_t unknown260;
    uint32_t unknown268;
    unsigned char unknown26C;
    unsigned char unknown26D;
    unsigned char unknown26E;
    unsigned char color_type;
    uint64_t unknown270;
    uint64_t unknown278;
    uint64_t unknown280;
    uint64_t unknown288;
    uint64_t unknown290;
    uint64_t unknown298;
    uint64_t unknown2A0;
    uint64_t unknown2A8;
    int gamma_shift;
    int gamma;
    int screen_gamma;
    unsigned char* gamma_table;
    uint16_t** gamma_16_table;
    unsigned char* gamma_from_1;
    unsigned char* gamma_to_1;
    uint16_t** gamma_16_from_1;
    uint16_t** gamma_16_to_1;
    png_color_8 sig_bit;
};

// src: libpng transformation flags and fixed-point gamma representation
enum
{
    PNG_COLOR_MASK_COLOR = 2,
    PNG_COMPOSE = 0x80,
    PNG_RGB_TO_GRAY = 0x600000,
    PNG_16_TO_8 = 0x400,
    PNG_SCALE_16_TO_8 = 0x4000000,
    PNG_MAX_GAMMA_8 = 11,
    PNG_FP_1 = 100000
};

void png_warning(const png_struct_def* png_ptr, const char* warning);
void png_destroy_gamma_table(png_struct_def* png_ptr);
int png_reciprocal2(int gamma, int screen_gamma);
int png_reciprocal(int gamma); // src: shared symbol map
void png_build_8bit_table(png_struct_def* png_ptr, unsigned char** table, int gamma);
void png_build_16to8_table(png_struct_def* png_ptr, uint16_t*** table, unsigned int shift, int gamma);
void png_build_16bit_table(png_struct_def* png_ptr, uint16_t*** table, unsigned int shift, int gamma);

// src: libpng gamma lookup table construction
void png_build_gamma_table(png_struct_def* png_ptr, int bit_depth)
{
    if (png_ptr->gamma_table != NULL || png_ptr->gamma_16_table != NULL)
    {
        png_warning(png_ptr, "gamma table being rebuilt");
        png_destroy_gamma_table(png_ptr);
    }

    if (bit_depth <= 8)
    {
        png_build_8bit_table(png_ptr, &png_ptr->gamma_table,
            png_ptr->screen_gamma > 0 ? png_reciprocal2(png_ptr->gamma, png_ptr->screen_gamma) : PNG_FP_1);

        if ((png_ptr->transformations & (PNG_COMPOSE | PNG_RGB_TO_GRAY)) != 0)
        {
            double inverse = floor(1E10 / png_ptr->gamma + .5);
            int to_linear = inverse <= 2147483647. && inverse >= -2147483648. ? static_cast<int>(inverse) : 0;
            png_build_8bit_table(png_ptr, &png_ptr->gamma_to_1, to_linear);
            png_build_8bit_table(png_ptr, &png_ptr->gamma_from_1,
                png_ptr->screen_gamma > 0 ? png_reciprocal(png_ptr->screen_gamma) : png_ptr->gamma);
        }
    }
    else
    {
        unsigned char sig_bit;
        if ((png_ptr->color_type & PNG_COLOR_MASK_COLOR) != 0)
        {
            sig_bit = png_ptr->sig_bit.red;
            if (png_ptr->sig_bit.green > sig_bit)
                sig_bit = png_ptr->sig_bit.green;
            if (png_ptr->sig_bit.blue > sig_bit)
                sig_bit = png_ptr->sig_bit.blue;
        }
        else
            sig_bit = png_ptr->sig_bit.gray;

        unsigned char shift;
        if (sig_bit > 0 && sig_bit < 16)
            shift = static_cast<unsigned char>(16 - sig_bit);
        else
            shift = 0;

        if ((png_ptr->transformations & (PNG_16_TO_8 | PNG_SCALE_16_TO_8)) != 0 && shift < 16 - PNG_MAX_GAMMA_8)
            shift = 16 - PNG_MAX_GAMMA_8;
        if (shift > 8)
            shift = 8;

        png_ptr->gamma_shift = shift;
        if ((png_ptr->transformations & (PNG_16_TO_8 | PNG_SCALE_16_TO_8)) != 0)
        {
            int gamma;
            if (png_ptr->screen_gamma > 0)
            {
                double product = floor(png_ptr->gamma * 1E-5 * png_ptr->screen_gamma + .5);
                gamma = product <= 2147483647. && product >= -2147483648. ? static_cast<int>(product) : 0;
            }
            else
                gamma = PNG_FP_1;
            png_build_16to8_table(png_ptr, &png_ptr->gamma_16_table, shift, gamma);
        }
        else
            png_build_16bit_table(png_ptr, &png_ptr->gamma_16_table, shift,
                png_ptr->screen_gamma > 0 ? png_reciprocal2(png_ptr->gamma, png_ptr->screen_gamma) : PNG_FP_1);

        if ((png_ptr->transformations & (PNG_COMPOSE | PNG_RGB_TO_GRAY)) != 0)
        {
            double inverse = floor(1E10 / png_ptr->gamma + .5);
            int to_linear = inverse <= 2147483647. && inverse >= -2147483648. ? static_cast<int>(inverse) : 0;
            png_build_16bit_table(png_ptr, &png_ptr->gamma_16_to_1, shift, to_linear);
            png_build_16bit_table(png_ptr, &png_ptr->gamma_16_from_1, shift,
                png_ptr->screen_gamma > 0 ? png_reciprocal(png_ptr->screen_gamma) : png_ptr->gamma);
        }
    }
}
}   // namespace ns_png_build_gamma_table

// @f4 0x14245b190
uint64_t png_info_destroy(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t png_destroy_struct_2(uint64_t, uint64_t, uint64_t);

void png_destroy_info_struct(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg2);
            if (!(value311 == 0)) {
                png_info_destroy(arg1, value311, arg3, arg4);
                const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x430);
                const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x440);
                png_destroy_struct_2(value311, value541, value471);
                *reinterpret_cast<uint64_t*>(arg2) = 0;
            }
        }
    }
}
