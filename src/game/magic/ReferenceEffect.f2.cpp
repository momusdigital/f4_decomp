// Functions of game/magic/ReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140c7c190  game/magic/ReferenceEffect.cpp:142
// Reasoned: whether forced (0x40) or the value (0x10) is within [0, limit (0x20)).
struct ReferenceEffect
{
    bool ReferenceEffect_CheckAge() const;

    uint8_t unk00[0x10];
    float   fLifetime; // 0x10
    uint8_t unk14[0xc];
    float   fAge; // 0x20
    uint8_t unk24[0x1c];
    bool    bFinished; // 0x40
};

bool ReferenceEffect::ReferenceEffect_CheckAge() const
{
    return bFinished || (fLifetime >= 0.0f && fLifetime < fAge);
}
