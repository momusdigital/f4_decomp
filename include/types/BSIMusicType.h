// BSIMusicType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSIMusicTrack.h"

class BSIMusicType
{
public:
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool);
    virtual void DoApplyDuckingAttenuation(unsigned short);
    virtual void DoClearDucking();
    virtual void DoPrepare();
    virtual ~BSIMusicType();
    void SetTypeStatus(int);
    bool GetFlag(unsigned int) const;
    unsigned int GetFlags() const;
    void Pause();
    void Finish(bool);
    void ClearDucking();
    bool QCycleTracks() const;
    bool QUseTrackOrder() const;

    unsigned int uiFlags;   // 0x8
    unsigned char ucPriority;   // 0xc
    unsigned char ucPadding;   // 0xd
    unsigned short usDucksOtherMusicBy;   // 0xe
    float fFadeTime;   // 0x10
    unsigned int uiCurrentTrackIndex;   // 0x14
    BSTArray<unsigned int,BSTArrayHeapAllocator> TrackHistoryA;   // 0x18
    BSTArray<BSIMusicTrack *,BSTArrayHeapAllocator> TracksA;   // 0x30
    int eTypeStatus;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QPlaysOnce() const;
};   // 0x50
