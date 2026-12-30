// Functions of shared/tesforms/gameplay/BGSSoundCategory in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1404bd8e0  shared/tesforms/gameplay/BGSSoundCategory.cpp:289
extern float real_3f800000;
extern float real_3dcccccd;

struct BGSSoundCategory
{
    uint8_t unknown000[0x5c];
    float fMinFrequencyMult;
    void SetMinFrequencyMult(float value);
};

void BGSSoundCategory::SetMinFrequencyMult(float afMultiplier)
{
    if (afMultiplier > real_3f800000)
    {
        fMinFrequencyMult = real_3f800000;
        return;
    }
    if (afMultiplier < real_3dcccccd)
    {
        fMinFrequencyMult = real_3dcccccd;
        return;
    }
    fMinFrequencyMult = afMultiplier;
}
