#include "f4_common.h"
#include <xaudio2.h>
#include <xaudio2fx.h>

// The engine uses the device-index interface of XAudio2 2.7.
enum XAUDIO2_DEVICE_ROLE
{
    DefaultGameDevice = 8
};

struct XAUDIO2_DEVICE_DETAILS
{
    WCHAR DeviceID[256];
    WCHAR DisplayName[256];
    XAUDIO2_DEVICE_ROLE Role;
    WAVEFORMATEXTENSIBLE OutputFormat;
};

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
    virtual HRESULT CreateMasteringVoice(IXAudio2MasteringVoice**, UINT32, UINT32,
        UINT32, UINT32, const XAUDIO2_EFFECT_CHAIN*) = 0;
};

namespace
{
    // Field names inferred from reverb setup and interpolation.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS startParams;
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 startTime;
        UINT64 endTime;
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        bool SetupMasteringVoice(bool aProtected);
    private:
        IXAudio2_7* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
    };

    // src: PC_PDB_2019 0x141af4b90
    bool BSXAudio2Graph::SetupMasteringVoice(bool aProtected)
    {
        UINT32 uidevices = 0;
        engine->GetDeviceCount(&uidevices);
        UINT32 deviceIndex = 0;
        bool success = uidevices != 0;
        if (success)
        {
            bool found = false;
            for (UINT32 i = 0; !found && i < uidevices; ++i)
            {
                XAUDIO2_DEVICE_DETAILS deviceDetails = {0};
                engine->GetDeviceDetails(i, &deviceDetails);
                if (deviceDetails.Role & DefaultGameDevice)
                {
                    deviceIndex = i;
                    found = true;
                    channelMask = deviceDetails.OutputFormat.dwChannelMask;
                    channels = deviceDetails.OutputFormat.Format.nChannels;
                }
            }
            if (!found)
            {
                XAUDIO2_DEVICE_DETAILS deviceDetails = {0};
                engine->GetDeviceDetails(0, &deviceDetails);
                channelMask = deviceDetails.OutputFormat.dwChannelMask;
                channels = deviceDetails.OutputFormat.Format.nChannels;
            }
        }
        if (success && SUCCEEDED(engine->CreateMasteringVoice(&masteringVoice, channels,
            48000, 0, deviceIndex, NULL)))
            return true;
        return false;
    }
}
