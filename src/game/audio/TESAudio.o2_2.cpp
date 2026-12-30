// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x140c8d940  game/audio/TESAudio.cpp:1541
class BGSSoundDescriptorForm;
struct BGSSoundKeywordMapping
{
    bool TESAudio_GetAttackDescriptor(float distance, void** model, bool* near);

    uint8_t unk00[0x80];
    BGSSoundDescriptorForm*   pDescriptor;  // 0x80
    uint8_t unk88[8];
    BGSSoundDescriptorForm*   pVATSDescriptor; // 0x90
    float   fVATSDescThreshold; // 0x98
};

// Picks the near model within its range, otherwise the far one; true when one was found.
bool BGSSoundKeywordMapping::TESAudio_GetAttackDescriptor(float aTimeMult, void** arpDescriptor, bool* near)
{
    void* m;
    bool n;
    if (pVATSDescriptor && !(aTimeMult > fVATSDescThreshold))
    {
        m = pVATSDescriptor;
        n = true;
    }
    else
    {
        m = pDescriptor;
        n = false;
    }
    *arpDescriptor = m;
    *near = n;
    return *arpDescriptor != NULL;
}
