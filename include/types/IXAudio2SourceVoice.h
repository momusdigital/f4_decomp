// IXAudio2SourceVoice: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IXAudio2Voice.h"

struct IXAudio2Voice;
struct XAUDIO2_BUFFER;
struct XAUDIO2_BUFFER_WMA;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_FILTER_PARAMETERS;
struct XAUDIO2_VOICE_DETAILS;
struct XAUDIO2_VOICE_SENDS;
struct XAUDIO2_VOICE_STATE;

struct IXAudio2SourceVoice : public IXAudio2Voice
{
public:
    virtual long Start(unsigned int, unsigned int);
    virtual long Stop(unsigned int, unsigned int);
    virtual long SubmitSourceBuffer(const XAUDIO2_BUFFER *, const XAUDIO2_BUFFER_WMA *);
    virtual long FlushSourceBuffers();
    virtual long Discontinuity();
    virtual long ExitLoop(unsigned int);
    virtual void GetState(XAUDIO2_VOICE_STATE *);
    virtual long SetFrequencyRatio(float, unsigned int);
    virtual void GetFrequencyRatio(float *);
    virtual long SetSourceSampleRate(unsigned int);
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
