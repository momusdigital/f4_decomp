// src/f4staging/f4blk_140eb0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x140eb71f0
namespace f4m_140eb71f0 {
extern float DAT_143758d90;

struct UI
{
    bool FUN_142042160(const BSFixedString& name);
};

extern UI* DAT_1458d0898;

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

struct OBJ_REFR
{
    uint8_t pad[0x10];
    NiPoint3A Location;
};

struct TESObjectREFR
{
    uint8_t pad[0xc0];
    OBJ_REFR data;
};

struct PlayerCharacter
{
    uint8_t pad[0xd0];
    NiPoint3A Location;
    uint8_t pad2[0xbf4];
    float fTelekinesisDistance;

    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

const BSFixedString& FUN_14204ca50();

// src: PC_PDB_2019 0x140eb71f0
bool PlayerCharacter::CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const
{
    bool result = false;
    if (apRef != nullptr)
    {
        UI* ui = DAT_1458d0898;
        if (!ui->FUN_142042160(FUN_14204ca50()))
        {
            float telek = fTelekinesisDistance;
            float range = DAT_143758d90;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&apRef->data.Location.x), _mm_load_ps(&this->Location.x));
            if (range <= telek)
                range = telek;
            float dx = delta.m128_f32[0];
            float dy = delta.m128_f32[1];
            float dz = delta.m128_f32[2];
            float dist2 = dy * dy;
            dist2 += dx * dx;
            dist2 += dz * dz;
            if (range * range >= dist2)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140eb71f0
