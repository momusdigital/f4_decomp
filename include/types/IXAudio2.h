// IXAudio2: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct IXAudio2EngineCallback;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;
struct IXAudio2SubmixVoice;
struct IXAudio2VoiceCallback;
struct XAUDIO2_DEBUG_CONFIGURATION;
struct XAUDIO2_DEVICE_DETAILS;
struct XAUDIO2_EFFECT_CHAIN;
struct XAUDIO2_PERFORMANCE_DATA;
struct XAUDIO2_VOICE_SENDS;
struct _GUID;
struct tWAVEFORMATEX;

struct IXAudio2 : public IUnknown
{
public:
    virtual long GetDeviceCount(unsigned int *);
    virtual long GetDeviceDetails(unsigned int, XAUDIO2_DEVICE_DETAILS *);
    virtual long Initialize(unsigned int, int);
    virtual long RegisterForCallbacks(IXAudio2EngineCallback *);
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback *);
    virtual long CreateSourceVoice(IXAudio2SourceVoice **, const tWAVEFORMATEX *, unsigned int, float, IXAudio2VoiceCallback *, const XAUDIO2_VOICE_SENDS *, const XAUDIO2_EFFECT_CHAIN *);
    virtual long CreateSubmixVoice(IXAudio2SubmixVoice **, unsigned int, unsigned int, unsigned int, unsigned int, const XAUDIO2_VOICE_SENDS *, const XAUDIO2_EFFECT_CHAIN *);
    virtual long CreateMasteringVoice(IXAudio2MasteringVoice **, unsigned int, unsigned int, unsigned int, unsigned int, const XAUDIO2_EFFECT_CHAIN *);
    virtual long StartEngine();
    virtual void StopEngine();
    virtual long CommitChanges(unsigned int);
    virtual void GetPerformanceData(XAUDIO2_PERFORMANCE_DATA *);
    virtual void SetDebugConfiguration(const XAUDIO2_DEBUG_CONFIGURATION *, void *);
    virtual long QueryInterface(const _GUID &, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};   // 0x8
