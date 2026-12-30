// IXAudio2Voice: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_FILTER_PARAMETERS;
struct XAUDIO2_VOICE_DETAILS;
struct XAUDIO2_VOICE_SENDS;

struct IXAudio2Voice
{
public:
    virtual void GetVoiceDetails(XAUDIO2_VOICE_DETAILS *);
    virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *);
    virtual long SetEffectChain(const XAUDIO2_EFFECT_CHAIN *);
    virtual long EnableEffect(unsigned int, unsigned int);
    virtual long DisableEffect(unsigned int, unsigned int);
    virtual void GetEffectState(unsigned int, int *);
    virtual long SetEffectParameters(unsigned int, const void *, unsigned int, unsigned int);
    virtual long GetEffectParameters(unsigned int, void *, unsigned int);
    virtual long SetFilterParameters(const XAUDIO2_FILTER_PARAMETERS *, unsigned int);
    virtual void GetFilterParameters(XAUDIO2_FILTER_PARAMETERS *);
    virtual long SetOutputFilterParameters(IXAudio2Voice *, const XAUDIO2_FILTER_PARAMETERS *, unsigned int);
    virtual void GetOutputFilterParameters(IXAudio2Voice *, XAUDIO2_FILTER_PARAMETERS *);
    virtual long SetVolume(float, unsigned int);
    virtual void GetVolume(float *);
    virtual long SetChannelVolumes(unsigned int, const float *, unsigned int);
    virtual void GetChannelVolumes(unsigned int, float *);
    virtual long SetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, const float *, unsigned int);
    virtual void GetOutputMatrix(IXAudio2Voice *, unsigned int, unsigned int, float *);
    virtual void DestroyVoice();
};   // 0x8
