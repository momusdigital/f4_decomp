#include "f4_common.h"
#include "BSTArray.h"
#include <xaudio2.h>
#include <xaudio2fx.h>

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const {
        return (capacity >> 31) ? localBuffer : pHeapBuffer;
    }
private:
    unsigned int capacity;
    union {
        void* pHeapBuffer;
        unsigned char localBuffer[Bytes]; // Inline element storage.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->QBuffer())[index];
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

namespace {
    class MonitorAPO;

    // Entry and graph field names inferred from monitor creation and reverb setup.
    struct MonitorEntry {
        MonitorAPO* effect;
        IXAudio2SubmixVoice* voice;
    };
}

extern BSTSmallArray<MonitorEntry, 8> ActiveMonitorsA; // ActiveMonitorsA

namespace {
    struct ReverbEntry {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00; // meaning unknown
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 uiUnknown78; // meaning unknown
        UINT64 uiUnknown80; // meaning unknown
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback {
        IXAudio2* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
        bool callbacksRegistered;
        bool uiUnknown131; // meaning unknown
        bool monitorEnabled;
    public:
        void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels,
                                   unsigned int auiMonitorID, float afSendLevel);
    };

    // src: PC_PDB_2019 0x141af4990
    void BSXAudio2Graph::SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels,
                                               unsigned int auiMonitorID, float afSendLevel) {
        if (monitorEnabled && apVoice && ActiveMonitorsA[auiMonitorID].effect && ActiveMonitorsA[auiMonitorID].voice) {
            if (auiInChannels == 1) {
                IXAudio2SubmixVoice* pMonitorVoice = ActiveMonitorsA[auiMonitorID].effect && ActiveMonitorsA[auiMonitorID].voice ? ActiveMonitorsA[auiMonitorID].voice : NULL;
                apVoice->SetOutputMatrix(pMonitorVoice, 1, 1, &afSendLevel);
            } else if (auiInChannels == 2) {
                float fmonLevelA[2] = {afSendLevel * 0.5011872f, afSendLevel * 0.5011872f};
                IXAudio2SubmixVoice* pMonitorVoice = ActiveMonitorsA[auiMonitorID].effect && ActiveMonitorsA[auiMonitorID].voice ? ActiveMonitorsA[auiMonitorID].voice : NULL;
                apVoice->SetOutputMatrix(pMonitorVoice, 2, 1, fmonLevelA);
            }
        }
    }
}
