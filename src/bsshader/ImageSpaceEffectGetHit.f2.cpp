// Functions of bsshader/ImageSpaceEffectGetHit in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142899c40  bsshader/ImageSpaceEffectGetHit.cpp:141
struct ImageSpaceEffectGetHit_IsActive_State
{
    uint8_t unk00[0xec];
    float   value; // 0xec
};

extern bool ImageSpaceEffectGetHit_bDisable;
extern ImageSpaceEffectGetHit_IsActive_State* ImageSpaceManager_pInstance;

// Reasoned: whether not suppressed and the value is positive.
bool ImageSpaceEffectGetHit_IsActive()
{
    return !ImageSpaceEffectGetHit_bDisable && ImageSpaceManager_pInstance->value > 0.0f;
}
