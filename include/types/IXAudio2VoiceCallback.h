// IXAudio2VoiceCallback: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct IXAudio2VoiceCallback
{
public:
    virtual void OnVoiceProcessingPassStart(unsigned int);
    virtual void OnVoiceProcessingPassEnd();
    virtual void OnStreamEnd();
    virtual void OnBufferStart(void *);
    virtual void OnBufferEnd(void *);
    virtual void OnLoopEnd(void *);
    virtual void OnVoiceError(void *, long);
};   // 0x8
