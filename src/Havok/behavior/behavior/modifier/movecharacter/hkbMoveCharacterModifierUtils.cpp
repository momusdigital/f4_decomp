// Functions of Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fd3530  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierUtils.cpp:15
struct Tracks
{
    uint8_t pad0[0x14];
    int16_t m14;
    uint8_t pad16[8];
};

struct hkbGeneratorOutput
{
    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbModifier;

struct hkbMoveCharacterModifier
{
    hkbModifier* base;
    uint8_t pad8[0x58];
    __m128 m_offsetPerSecondMS;
    float m_timeSinceLastModify;
};

struct hkbMoveCharacterModifierUtils
{
    static void modifyInternal(hkbMoveCharacterModifier& mod, hkbGeneratorOutput& inOut, float timeOffset);
};

extern "C" void hkVector4f_setRotatedDir_hkQuaternionf(hkVector4f* result, const hkQuaternionf* rot, const hkVector4f* dir);

// src: PC_PDB_2019 0x141fd3530
void hkbMoveCharacterModifierUtils::modifyInternal(hkbMoveCharacterModifier& mod, hkbGeneratorOutput& inOut, float timeOffset)
{
    float elapsed = mod.m_timeSinceLastModify;
    if (!(elapsed > 0.0f))
        return;

    elapsed += timeOffset;
    __m128 wide = _mm_set1_ps(elapsed);
    __m128 offsetMS = _mm_mul_ps(wide, mod.m_offsetPerSecondMS);
    Tracks* tracks = inOut.m_tracks;
    hkQuaternionf* rot = (hkQuaternionf*)((uint8_t*)tracks + 0x10 + tracks->m14);
    hkVector4f offsetWS;
    hkVector4f_setRotatedDir_hkQuaternionf(&offsetWS, rot, (const hkVector4f*)&offsetMS);
    Tracks* outTracks = inOut.m_tracks;
    __m128* dst = (__m128*)((uint8_t*)outTracks + outTracks->m14);
    _mm_store_ps((float*)dst, _mm_add_ps(_mm_load_ps((const float*)dst), *(__m128*)&offsetWS));
}
