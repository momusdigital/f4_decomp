// BGSMusicSingleTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSMusicTrack.h"

class TESFile;

class BGSMusicSingleTrack : public BGSMusicTrack
{
public:
    virtual ~BGSMusicSingleTrack();
    virtual void Load(TESFile *);
    virtual void DoUpdate();
    virtual void DoFinish(bool, float);
    virtual void DoSetDuckingAttenuation(unsigned short);
    virtual void DoClearDucking();
    virtual float GetDurationImpl() const;

    __declspec(align(8)) uint8_t TrackID[0xc];   // BSResource::ID, 0x18
    __declspec(align(4)) uint8_t FinaleID[0xc];   // BSResource::ID, 0x24
    BSTArray<float,BSTArrayHeapAllocator> CuePointsA;   // 0x30
    unsigned int uiNextCuePoint;   // 0x48
    unsigned int uiLoopsRemaining;   // 0x4c
    unsigned int uiLastKnownPlaybackPosition;   // 0x50
    void *pLoopData;   // BGSMusicSingleTrack::LoopData *, 0x58
    BSSoundHandle hTrackHandle;   // 0x60
    BSSoundHandle hFinaleHandle;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTrackTypeS();
};   // 0x70
