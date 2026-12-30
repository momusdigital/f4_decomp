// Functions of lib/libpng-1.5.13/pngtrans in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>

// @f4 0x14247e3f0
// src: reasoned - null-checked bit setter at +0x15c
void png_set_bgr(void* self)
{
    if (self) {
        *(unsigned int*)((char*)self + 0x15c) |= 1u;
    }
}

// @f4 0x14247e400
// The object whose flag is raised.  src: reasoned name
struct FlaggedObject {
    char pad00[0x15C];
    uint32_t flags;    // +0x15C
    char pad160[0x110];
    uint8_t kind;      // +0x270
};

// Raises the flag when the object is of the expected kind.  src: reasoned name
void png_set_swap(FlaggedObject* self)
{
    if (self != NULL && self->kind == 0x10)
        self->flags |= 0x10;
}

// @f4 0x14247e420
// src: reasoned - small state transition helper on a runtime object.

struct AnimState
{
    // ... object data up to the flag word
    char           pad_000[0x15C];
    unsigned int   flags;      // 0x15C
    char           pad_160[0x270 - 0x160];
    unsigned char  stage;      // 0x270  current stage, must stay below 8
    unsigned char  nextStage;  // 0x271
};

void png_set_packing(AnimState *self)
{
    if (self == 0)
        return;

    if (self->stage >= 8)
        return;

    self->flags |= 4u;
    self->nextStage = 8;
}

// @f4 0x14247e440
void png_set_packswap(uint64_t arg1)
{
    if (arg1 == 0) {
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x270);
    if (value1 >= 8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 0x10000);
    return;
}

// @f4 0x14247e460
void png_set_shift(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 8);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x2f5) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x2f9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    }
}

// @f4 0x14247e480
uint32_t png_set_interlace_handling(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x26c);
        if (!(value1 == 0)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x15c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x15c) | 2);
            return 7;
        }
        return 1;
    }
    return 1;
}

// @f4 0x14247e4b0
namespace ns_png_set_filler {
struct DisplayState;

struct DisplayFlags
{
    uint32_t rendering;
    uint32_t changes;
};

struct RasterSettings
{
    uint8_t rasterType;
    uint8_t sourceMode;
    uint8_t quality;
    uint8_t rasterStyle;
    uint16_t reservedOptions;
    uint8_t effectiveMode;
    uint8_t reservedMode;
    uint16_t rasterFlags;
    uint16_t rasterOptions;
    uint16_t reservedScale;
    uint16_t rasterLimit;
    uint16_t scale;
};

void png_set_filler(DisplayState* state, uint16_t scale, uint32_t smoothing)
{
    if (state)
    {
        unsigned char* storage = reinterpret_cast<unsigned char*>(state);
        DisplayFlags& flags = *reinterpret_cast<DisplayFlags*>(storage + 0x158);
        RasterSettings& settings = *reinterpret_cast<RasterSettings*>(storage + 0x26e);
        flags.changes |= 0x8000;
        settings.scale = scale;
        if (smoothing == 1)
            flags.rendering |= 0x80;
        else
            flags.rendering &= ~0x80u;

        const uint8_t mode = settings.sourceMode;
        if (mode == 2)
            settings.effectiveMode = 4;
        if (settings.sourceMode == 0 && settings.quality >= 8)
            settings.effectiveMode = 2;
    }
}
}   // namespace ns_png_set_filler

// @f4 0x14247e510
struct ActorState {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    uint32_t moveFlags;    // 0x158
    volatile uint32_t stateFlags;   // 0x15C, shared state bits (always re-read)
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    uint32_t unk268;
    uint16_t unk26C;
    uint8_t unk26E;
    uint8_t knockState;    // 0x26F
    uint8_t lifeLevel;     // 0x270
    uint8_t unk271;
    uint8_t unk272;
    uint8_t unk273;
    uint8_t reaction;      // 0x274
    uint8_t unk275;
    uint16_t unk276;
    uint32_t unk278;
    uint16_t unk27C;
    uint16_t pose;          // 0x27E
};

// Applies a pose with the given mode and refreshes the reaction state.
void png_set_add_alpha(ActorState* state, uint16_t pose, int32_t mode)
{
    if (!state)
        return;
    state->stateFlags |= 0x8000;
    uint32_t flags = state->stateFlags;
    state->pose = pose;
    if (mode == 1)
        state->moveFlags |= 0x80;
    else
        state->moveFlags &= ~0x80u;
    if (state->knockState == 2)
        state->reaction = 4;
    if (state->knockState == 0 && state->lifeLevel >= 8)
        state->reaction = 2;
    state->stateFlags = flags | 0x1000000;
}

// @f4 0x14247e580
namespace ns_png_set_swap_alpha {
struct Object
{
    uint8_t unknown000[0x15c];
    uint32_t unknown15c;
};

void png_set_swap_alpha(Object* object)
{
    if (object != nullptr)
        object->unknown15c |= 0x20000;
}
}   // namespace ns_png_set_swap_alpha

// @f4 0x14247e5a0
namespace ns_png_set_invert_alpha {
struct Object
{
    uint8_t unknown000[0x15c];
    uint32_t flags;
};

void png_set_invert_alpha(Object* object)
{
    if (object != nullptr)
        object->flags |= 0x80000;
}
}   // namespace ns_png_set_invert_alpha

// @f4 0x14247e5c0
// src: reasoned - null-checked bit setter at +0x15c (bit 0x20)
void png_set_invert_mono(void* self)
{
    if (self) {
        *(unsigned int*)((char*)self + 0x15c) |= 0x20u;
    }
}

// @f4 0x14247ebb0
void png_set_user_transform_info(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x148) = arg2;
        *reinterpret_cast<uint8_t*>(arg1 + 0x150) = static_cast<uint8_t>(arg3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x151) = static_cast<uint8_t>(arg4);
    }
}

// @f4 0x14247ebd0
namespace ns_png_get_user_transform_ptr {
struct DisplayResource;

struct DisplayState
{
    std::aligned_storage<0x148, 8>::type renderingState;
    DisplayResource* resource;
};

DisplayResource* png_get_user_transform_ptr(const DisplayState* display)
{
    if (!display)
        return nullptr;
    return display->resource;
}
}   // namespace ns_png_get_user_transform_ptr

// @f4 0x14247ebe0
struct Header
{
    uint8_t unknown000[0x20c];
    uint32_t unknown20c;
};

uint32_t png_get_current_row_number(const Header* object)
{
    if (object != nullptr)
        return object->unknown20c;
    return -1;
}

// @f4 0x14247ebf0
namespace ns_png_get_current_pass_number {
struct Object;

struct Object
{
	char pad00[0x26d];
	unsigned char u26d;
};

unsigned char png_get_current_pass_number(Object* apThis)
{
	if (apThis)
	{
	return (unsigned char)apThis->u26d;
	}
	return 8;
}
}   // namespace ns_png_get_current_pass_number
