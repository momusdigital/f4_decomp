// BSSoundInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSoundInfo
{
public:
    BSSoundInfo *pNext;   // 0x0
    unsigned __int64 uiDuration;   // 0x8
    float fFrequency;   // 0x10
    float fVolume;   // 0x14
    unsigned int iID;   // 0x18
    unsigned int uiSoundType;   // 0x1c
    unsigned int uiPlaybackPositionMS;   // 0x20
    bool bIsPlaying;   // 0x24
    bool bIsPaused;   // 0x25

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetVolume() const;
    unsigned int GetType() const;
    bool IsPlaying() const;
    bool IsPaused() const;
};   // 0x28
