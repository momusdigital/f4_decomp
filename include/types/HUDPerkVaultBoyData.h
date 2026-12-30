// HUDPerkVaultBoyData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BGSSoundDescriptorForm;

struct HUDPerkVaultBoyData
{
public:
    BSFixedString SwfName;   // 0x0
    const BGSSoundDescriptorForm *pSoundForm;   // 0x8
    bool VATSCritAppliedAnim;   // 0x10
    bool VATSCritFilledAnim;   // 0x11
    bool DialogueSpeechChallengeAnim;   // 0x12
};   // 0x18
