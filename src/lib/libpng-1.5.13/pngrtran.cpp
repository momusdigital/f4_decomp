// Functions of lib/libpng-1.5.13/pngrtran in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14245fea0
namespace ns_png_set_background_fixed {
extern "C" void png_warning(void* self, const void* data);

// Data copied into the record when it is activated.
struct F4Source {
    uint64_t value;
    uint16_t tail;
};

extern const F4Source str_Application_must_supply_a_known_backgrou;

struct F4Record {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint32_t flags158;
    uint32_t flags15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint8_t  byte280;
    uint8_t  unk281;
    uint16_t unk282;
    uint32_t dword284;
    uint64_t qword288;
    uint16_t word290;
    uint16_t unk292;
    uint32_t unk294;
};

void png_set_background_fixed(F4Record* self, const F4Source* source, uint32_t kind, uint32_t enable, uint32_t extra)
{
    F4Record* p = self;
    if (!self)
        return;
    if (!kind) {
        png_warning(self, &str_Application_must_supply_a_known_backgrou);
        return;
    }
    uint32_t flags = self->flags15c;
    flags = (flags & ~0x800000u) | 0x40080u;
    p->flags158 &= ~0x2000u;
    p->flags15c = flags;
    p->qword288 = source->value;
    p->word290 = source->tail;
    p->byte280 = (uint8_t)kind;
    p->dword284 = extra;
    if (enable)
        p->flags15c = flags | 0x100u;
    else
        p->flags15c = flags & ~0x100u;
}
}   // namespace ns_png_set_background_fixed

// @f4 0x14245ff30
namespace ns_png_set_background {
struct Tag {};

int png_fixed(void*, double, const char*, int);
void png_set_background_fixed(void*, void*, int, int, int);

void png_set_background(void* apArg1, void* apArg2, int apArg3, int apArg4, double apArg5, Tag)
{
    png_set_background_fixed(apArg1, apArg2, apArg3, apArg4, png_fixed(apArg1, apArg5, "png_set_background", apArg4));
}
}   // namespace ns_png_set_background

// @f4 0x14245ff90
// src: REASONED sets bit 26 in the optional object's flag word.
void SetOptionalObjectFlag26(void* object) {
    if (object) {
        uint32_t* flags = reinterpret_cast<uint32_t*>(
            static_cast<unsigned char*>(object) + 0x15C);
        *flags |= 0x04000000;
    }
}

// @f4 0x14245ffb0
struct png_set_strip_16_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x400 on the object, if there is one.
void png_set_strip_16(png_set_strip_16_Object* object)
{
    if (object)
        object->flags |= 0x400;
}

// @f4 0x14245ffd0
struct png_set_strip_alpha_Object
{
    uint8_t  unk000[0x15c];
    uint32_t flags; // 0x15c
};

// Reasoned: sets flag 0x40000 on the object, if there is one.
void png_set_strip_alpha(png_set_strip_alpha_Object* object)
{
    if (object)
        object->flags |= 0x40000;
}

// @f4 0x14245fff0
extern "C" uint32_t translate_gamma_flags(void* self, uint32_t value, uint32_t flag)
{
    if (value == 0xFFFFFFFF || value == 0xFFFE7960) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) |= 0x1000;
        return flag != 0 ? 0x35B60 : 0xB18F;
    }
    if (value == 0xFFFFFFFE || value == 0xFFFF3CB0) {
        return flag != 0 ? 0x250AC : 0x10175;
    }
    return value;
}

// @f4 0x142460c20
struct FunctionState
{
    char pad0000[0x158];
    uint32_t flags;
    char pad015C[0x158];
    uint32_t secondCode;
    uint32_t firstCode;
};

void png_set_gamma_fixed(FunctionState* obj, uint32_t first, uint32_t second)
{
    if (!obj)
        return;

    if (first == 0xFFFFFFFF || first == 0xFFFE7960) {
        obj->flags |= 0x1000;
        first = 0x35B60;
    } else {
        if (first == 0xFFFFFFFE || first == 0xFFFF3CB0)
            first = 0x250AC;
    }

    if (second == 0xFFFFFFFF || second == 0xFFFE7960) {
        obj->flags |= 0x1000;
        second = 0xB18F;
    } else {
        if (second == 0xFFFFFFFE || second == 0xFFFF3CB0)
            second = 0x10175;
    }

    obj->secondCode = second;
    obj->firstCode = first;
}

// @f4 0x142460db0
namespace ns_png_set_expand {
struct ObjectState
{
    uint8_t pad00[0x158];
    uint32_t flagsA;
    uint32_t flagsB;
};

void png_set_expand(ObjectState* state)
{
    if (state != 0) {
        state->flagsB |= 0x2001000;
        state->flagsA &= 0xffffffbf;
    }
}
}   // namespace ns_png_set_expand

// @f4 0x142460dd0
namespace ns_png_set_palette_to_rgb {
struct ObjectState
{
    uint8_t pad00[0x158];
    uint32_t flagsA;
    uint32_t flagsB;
};

void png_set_palette_to_rgb(ObjectState* state)
{
    if (state != 0) {
        state->flagsB |= 0x2001000;
        state->flagsA &= 0xffffffbf;
    }
}
}   // namespace ns_png_set_palette_to_rgb

// @f4 0x142460df0
// The object whose flags are updated.  src: reasoned name
struct FlagObject
{
    uint8_t m_auGap00[0x158];
    uint32_t m_uField158;  // 0x158
    uint32_t m_uField15c;  // 0x15c
};

// src: reasoned name — sets the line flag and clears the other.
void png_set_expand_gray_1_2_4_to_8(FlagObject* self)
{
    if (self)
    {
        self->m_uField15c |= 0x1000;
        self->m_uField158 &= ~0x40;
    }
}

// @f4 0x142460e10
struct Object;

struct Object
{
	char pad00[0x158];
	unsigned int u158;
	unsigned int u15c;
};

void png_set_tRNS_to_alpha(Object* apThis)
{
	apThis->u15c = apThis->u15c | 0x2001000;
	apThis->u158 = apThis->u158 & 0xffffffbf;
}

// @f4 0x142460e30
void png_set_expand_16(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 0x2001200);
        *reinterpret_cast<uint32_t*>(arg1 + 0x158) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x158) & 0xffffffbfu);
        *reinterpret_cast<uint32_t*>(arg1 + 0x158) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x158) | 0x4000);
    }
}

// @f4 0x142460e60
struct FlaggedObject
{
    uint8_t pad000[0x158];
    uint32_t flags;       // 0x158
    uint32_t extraFlags;  // 0x15c
};

// Sets bits 12 and 14 of the extra flags and clears bit 6 of the flags.
void png_set_gray_to_rgb(FlaggedObject* object)
{
    if (object)
    {
        object->extraFlags |= 0x5000;
        object->flags &= ~0x40u;
    }
}

// @f4 0x142461020
int png_muldiv(uint32_t* handle, uint32_t first, uint32_t second, uint32_t timeout);
int png_gamma_significant(uint32_t handle);

// Opens a handle for the two values with a 100000 timeout and starts it; returns nonzero on failure.
int png_gamma_threshold(uint32_t first, uint32_t second)
{
    uint32_t handle;
    if (png_muldiv(&handle, first, second, 100000) && !png_gamma_significant(handle))
        return 0;
    return 1;
}

// @f4 0x142464d60
struct PngRowInfo
{
    uint32_t width;
    size_t rowBytes;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t channels;
    uint8_t pixelDepth;
};

void png_do_expand_16(PngRowInfo* info, uint8_t* row)
{
    const uint8_t paletteColorType = 3;
    if (info->bitDepth == 8 && info->colorType != paletteColorType) {
        uint8_t* source = row + info->rowBytes;
        row = source + info->rowBytes;
        while (row > source) {
            row[-2] = row[-1] = *--source;
            row -= 2;
        }
        info->rowBytes *= 2;
        info->bitDepth = 16;
        info->pixelDepth = info->channels * 16;
    }
}
