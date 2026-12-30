#include "f4_common.h"
#include <xaudio2.h>
#include "types/XAUDIO2FX_REVERB_I3DL2_PARAMETERS.h"


struct XAUDIO2FX_REVERB_PARAMETERS
{
    float WetDryMix;
    UINT32 ReflectionsDelay;
    BYTE ReverbDelay, RearDelay, PositionLeft, PositionRight;
    BYTE PositionMatrixLeft, PositionMatrixRight, EarlyDiffusion, LateDiffusion;
    BYTE LowEQGain, LowEQCutoff, HighEQGain, HighEQCutoff;
    float RoomFilterFreq, RoomFilterMain, RoomFilterHF;
    float ReflectionsGain, ReverbGain, DecayTime, Density, RoomSize;
};

extern void ReverbConvertI3DL2ToNative(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS*,
                                      XAUDIO2FX_REVERB_PARAMETERS*);
extern const GUID GUID_6a93130e_1d53_41d1_a9cf_e758800bb179;
extern const GUID GUID_00000000_0000_0000_c000_000000000046;

struct XAUDIO2_DEVICE_DETAILS;
struct IXAudio2_7 : IUnknown
{
    virtual HRESULT GetDeviceCount(UINT32*) = 0;
    virtual HRESULT GetDeviceDetails(UINT32, XAUDIO2_DEVICE_DETAILS*) = 0;
    virtual HRESULT Initialize(UINT32, XAUDIO2_PROCESSOR) = 0;
    virtual HRESULT RegisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback*) = 0;
    virtual HRESULT CreateSourceVoice(IXAudio2SourceVoice**, const WAVEFORMATEX*, UINT32,
        float, IXAudio2VoiceCallback*, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
    virtual HRESULT CreateSubmixVoice(IXAudio2SubmixVoice**, UINT32, UINT32, UINT32,
        UINT32, const XAUDIO2_VOICE_SENDS*, const XAUDIO2_EFFECT_CHAIN*) = 0;
};

namespace
{
    // Field names of the used fields are inferred from their uses.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00;   // meaning unknown
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;   // the set converted and applied
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        bool SetupReverb();
    private:
        IXAudio2_7* engine;
        void* pUnknown10;   // meaning unknown
        ReverbEntry entries[2];
        uint32_t uiUnknown128;   // meaning unknown
        uint32_t uiUnknown12C;   // meaning unknown
        bool callbacksRegistered;
    };

    // src: PC_PDB_2019 0x141af4d20
    bool BSXAudio2Graph::SetupReverb()
    {
        bool created = false;
        for (ReverbEntry& entry : entries)
        {
            if (SUCCEEDED(CoCreateInstance(GUID_6a93130e_1d53_41d1_a9cf_e758800bb179, NULL, CLSCTX_INPROC_SERVER,
                                           GUID_00000000_0000_0000_c000_000000000046, reinterpret_cast<void**>(&entry.effect))))
            {
                XAUDIO2_EFFECT_DESCRIPTOR effectsA[] = {{ entry.effect, TRUE, 2 }};
                XAUDIO2_EFFECT_CHAIN effectChainC = { 1, effectsA };
                if (SUCCEEDED(engine->CreateSubmixVoice(&entry.voice, 2, 48000, 0, UINT32(-1),
                                                        NULL, &effectChainC)))
                {
                    XAUDIO2FX_REVERB_PARAMETERS nativeParams;
                    ReverbConvertI3DL2ToNative(&entry.targetParams, &nativeParams);
                    entry.voice->SetEffectParameters(0, &nativeParams, sizeof(nativeParams));
                    created = true;
                }
            }
        }
        if (created)
        {
            engine->RegisterForCallbacks(this);
            callbacksRegistered = true;
        }
        return created;
    }
}
