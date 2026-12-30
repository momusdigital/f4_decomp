// BGSAwakeSoundData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"

struct BGSAwakeSoundData
{
public:
    // src: PC_PDB_2019
    enum State
    {
        ASD_PLAYING,
        ASD_PAUSED,
        ASD_STOPPED,
        ASD_COUNT,
    };

    bool ShouldSave() const;

    BSSoundHandle hSound;   // 0x0
    unsigned int uiSoundFormID;   // 0x8
    float fVolume;   // 0xc
    int eState;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsDefault() const;
};   // 0x14
