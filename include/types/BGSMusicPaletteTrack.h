// BGSMusicPaletteTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSMusicTrack.h"
#include "types/BSIMusicTrack.h"

class TESFile;
class TESForm;

class BGSMusicPaletteTrack : public BGSMusicTrack
{
public:
    virtual ~BGSMusicPaletteTrack();
    virtual void Load(TESFile *);
    virtual void InitItem(TESForm *);
    virtual void DoUpdate();
    virtual void DoPause();
    virtual void DoFinish(bool, float);

    BSTArray<BSIMusicTrack *,BSTArrayHeapAllocator> pLayersA[3];   // 0x18
    int pPlayingIndexA[3];   // 0x60
    float fDuration;   // 0x6c
    float fFadeOutTime;   // 0x70
    unsigned __int64 uiPlayTime;   // 0x78
    unsigned __int64 uiPauseTime;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTrackTypeS();
};   // 0x88
