// BGSAddonNodeSoundHandleExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiExtraData.h"

class NiRTTI;

class BGSAddonNodeSoundHandleExtra : public NiExtraData
{
public:
    virtual ~BGSAddonNodeSoundHandleExtra();
    virtual const NiRTTI *GetRTTI() const;
    static void InitSDM();
    static void KillSDM();
    static void UpdateLoopingSounds();

    BSSoundHandle SoundHandle;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void RevertLoopingSounds();
};   // 0x20
