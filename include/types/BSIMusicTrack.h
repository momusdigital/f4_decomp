// BSIMusicTrack: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSIMusicTrack
{
public:
    // src: PC_PDB_2019
    enum MUSIC_STATUS
    {
        MS_INACTIVE,
        MS_PLAYING,
        MS_PAUSED,
        MS_FINISHING,
        MS_FINISHED,
    };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool, float);
    virtual float GetDurationImpl() const;
    virtual unsigned int GetType() const;
    virtual bool TestCanPlay() const;
    virtual int GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(unsigned short);
    virtual void DoClearDucking();
    void Update();
    void Play();
    void Finish(bool, float);
    float GetDuration() const;
    int GetStatus() const;

    int eTrackStatus;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Pause();
    unsigned int GetTrackType() const;
    bool IsPlaying() const;
    bool IsPaused() const;
    bool IsFinishing() const;
    bool IsFinished() const;
};   // 0x10
