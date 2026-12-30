// BSAudioInit: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSAudioCallbacks.h"

struct BSAudioInit
{
public:
    BSAudioCallbacks AudioCallbacks;   // 0x0
    BSFixedString SystemName;   // 0x18
    BSFixedString MissingAssetSoundFile;   // 0x20
    void *pExtIOInterface;   // const BSExternalAudioIO::ExternalIOInterface *, 0x28
    unsigned int uiInitialCacheSize;   // 0x30
    unsigned int uiMaxAudioCacheSize;   // 0x34
    unsigned int uiMaxSizeForCachedSound;   // 0x38
    unsigned int uiAudioHWThread;   // 0x3c
    unsigned int uiStreamingThreshold;   // 0x40
    float fDefaultMasterVolume;   // 0x44
    bool bRunDisabled;   // 0x48
    bool bEnableAudioCache;   // 0x49
    bool bEnableAsyncLoads;   // 0x4a
};   // 0x50
