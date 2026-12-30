// BGSMusicSilenceTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSMusicTrack.h"

class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    virtual ~BGSMusicSilenceTrack();

    float fDuration;   // 0x18
    unsigned __int64 uiPlayTime;   // 0x20
    unsigned __int64 uiPauseTime;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTrackTypeS();
};   // 0x30
