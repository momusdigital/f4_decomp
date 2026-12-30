#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_24.h"
#include "BSSimpleList.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "stddef.h"
#include "shared/BSIAudioEffectChain.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSISoundOutputModel.h"
#include "types/BSAudioDataSrcBase.h"
#include "types/tWAVEFORMATEX.h"
#include "types/IXAudio2Voice.h"
#include "types/IXAudio2VoiceCallback.h"
#include "types/X3DAUDIO_DISTANCE_CURVE_POINT.h"
#include "types/X3DAUDIO_DISTANCE_CURVE.h"
#include "types/BSXAudio2StreamState.h"

class BSSoundMessage;

namespace BSResource
{
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };
}


class BSGameSound
{
public:
    virtual void OutputModelChangedImpl() = 0;                      // 0x00
    virtual ~BSGameSound();                                         // 0x08
    virtual void unresolved_vfunc_02() = 0;                         // 0x10
    virtual void unresolved_vfunc_03() = 0;                         // 0x18
    virtual void unresolved_vfunc_04() = 0;                         // 0x20
    virtual void unresolved_vfunc_05() = 0;                         // 0x28
    virtual bool StartAsyncOpen() = 0;                              // 0x30
    virtual void unresolved_vfunc_07() = 0;                         // 0x38
    virtual void unresolved_vfunc_08() = 0;                         // 0x40
    virtual bool HandleExternalOpen() = 0;                          // 0x48
    virtual bool Prepare() = 0;                                     // 0x50
    virtual void Copy(BSGameSound* apTarget, bool abForClone);      // 0x58
    virtual void UpdateEmitterPosition() = 0;                       // 0x60
    virtual bool Update();                                          // 0x68
    virtual void UpdateFrequency() = 0;                             // 0x70
    virtual void unresolved_vfunc_15() = 0;                         // 0x78
    virtual void unresolved_vfunc_16() = 0;                         // 0x80
    virtual void SeekForClone(const BSGameSound& arOther) = 0;      // 0x88
    virtual void PlayImpl() = 0;                                    // 0x90
    virtual void unresolved_vfunc_19() = 0;                         // 0x98
    virtual void StopImpl(bool abFade) = 0;                         // 0xa0
    virtual void StartSyncedPlaybackImpl(BSGameSound& arOther) = 0; // 0xa8
    virtual void unresolved_vfunc_22() = 0;                         // 0xb0
    virtual void unresolved_vfunc_23() = 0;                         // 0xb8
    virtual void RecalcAttenuationCurveImpl() = 0;                  // 0xc0
    virtual void DoApplyEffectChain() = 0;                          // 0xc8
    virtual void DoApplyReverbIndex() = 0;                          // 0xd0
    virtual void SetEmitterPositionImpl(const NiPoint3& arPos) = 0; // 0xd8

    enum SoundTypeFlag
    {
        kTypeFlag_3D = 1u << 0,
        kTypeFlag_2D = 1u << 1,
        kTypeFlag_2DRadius = 1u << 2,
        kTypeFlag_SpatialMask = kTypeFlag_3D | kTypeFlag_2D | kTypeFlag_2DRadius,
        kTypeFlag_11 = 1u << 11,        // loop-related: the loop points go into the submitted buffer
        kTypeFlag_12 = 1u << 12,
        kTypeFlag_13 = 1u << 13
    };

    BSTSmallArrayHeapAllocator<24> MonitorsAAlloc;      // 0x08
    BSTArrayBase MonitorsABase;                         // 0x28
    uint32_t uiMonitorsATailPad;                        // 0x2c (BSTSmallArray<...,3> 8-byte alignment tail)
    NiPoint3 vBeamEnd;                                  // 0x30
    NiPoint3 BackupPosition;                            // 0x3c
    BSResource::ID File;                                // 0x48
    BSSimpleList<BSSoundMessage*> QueuedMessages;       // 0x58
    BSAudioDataSrcBase* spSource;                       // 0x68
    const BSISoundCategory* pCategory;                  // 0x70
    const BSISoundOutputModel* pOutputModel;            // 0x78
    const BSIAudioEffectChain* pEffectChain;            // 0x80
    uint64_t uiLastPositionSetTime;                     // 0x88
    uint32_t uiSoundID;                                 // 0x90
    uint32_t uiSoundTypeFlags;                          // 0x94
    uint32_t uiStateFlags;                              // 0x98
    uint32_t uiSourceID;                                // 0x9c
    uint32_t uiAlternateID;                             // 0xa0
    float fCurrentVolume;                               // 0xa4
    float fDistanceToListener;                          // 0xa8
    float fInitialFrequencyMult;                        // 0xac
    float fCurrentFreqModifier;                         // 0xb0
    uint16_t usStaticAttenuation;                       // 0xb4
    uint16_t usSystemAttenuation;                       // 0xb6
    uint16_t usDistanceAttenuation;                     // 0xb8
    uint16_t usFaderAttenuation;                        // 0xba
    uint8_t ucFreqBase;                                 // 0xbc
    uint8_t ucFreqVariance;                             // 0xbd
    uint8_t ucPriority;                                 // 0xbe
    uint8_t ucMaxDistCoeff;                             // 0xbf
    uint8_t ucReverbIndex;                              // 0xc0

protected:
    bool OpenResult(bool abSuccess);
};

static_assert(sizeof(BSGameSound) == 200, "BSGameSound size");
static_assert(offsetof(BSGameSound, QueuedMessages) == 88, "QueuedMessages");
static_assert(offsetof(BSGameSound, spSource) == 0x68, "spSource");
static_assert(offsetof(BSGameSound, uiSoundTypeFlags) == 148, "uiSoundTypeFlags");

// ---- XAudio2 2.8 (the Windows SDK's xaudio2.h): what BSXAudio2GameSound uses. Not in include/ yet.

typedef long HRESULT;
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)


// The SDK header packs its structures: XAUDIO2_BUFFER is 44 bytes (pContext at +0x24), XAUDIO2_BUFFER_WMA 12.
#pragma pack(push, 1)
struct XAUDIO2_BUFFER
{
    uint32_t Flags;
    uint32_t AudioBytes;
    const uint8_t* pAudioData;
    uint32_t PlayBegin;
    uint32_t PlayLength;
    uint32_t LoopBegin;
    uint32_t LoopLength;
    uint32_t LoopCount;
    void* pContext;
};

struct XAUDIO2_BUFFER_WMA
{
    const uint32_t* pDecodedPacketCumulativeBytes;
    uint32_t PacketCount;
};
#pragma pack(pop)

#define XAUDIO2_END_OF_STREAM 0x40u
#define XAUDIO2_LOOP_INFINITE 0xffu
#define WAVE_FORMAT_WMAUDIO2 0x161


class IXAudio2SourceVoice : public IXAudio2Voice
{
public:
    virtual HRESULT Start(uint32_t auiFlags, uint32_t auiOperationSet) = 0;                    // 0x98
    virtual HRESULT Stop(uint32_t auiFlags, uint32_t auiOperationSet) = 0;                     // 0xa0
    virtual HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* apBuffer, const XAUDIO2_BUFFER_WMA* apBufferWMA) = 0; // 0xa8
    virtual HRESULT FlushSourceBuffers() = 0;                                                  // 0xb0
    virtual HRESULT Discontinuity() = 0;                                                       // 0xb8
    virtual HRESULT ExitLoop(uint32_t auiOperationSet) = 0;                                    // 0xc0
    virtual void GetState(void* apVoiceState, uint32_t auiFlags) = 0;                          // 0xc8
    virtual HRESULT SetFrequencyRatio(float afRatio, uint32_t auiOperationSet) = 0;            // 0xd0
    virtual void GetFrequencyRatio(float* apRatio) = 0;                                        // 0xd8
};


#pragma pack(push, 1)

#pragma pack(pop)

// ---- the game's audio types this unit uses (not in include/ yet)


class BSXAudio2DataSrc : public BSAudioDataSrcBase
{
public:
    void GetLoopPoints(unsigned int& aruiLoopStart, unsigned int& aruiLoopEnd) const;
    unsigned int GetPlayBegin() const;

    uint8_t unk10[0x10];                                        // 0x10
    tWAVEFORMATEX Format;                                       // 0x20
    uint8_t unk34[0x24];                                        // 0x34
    const tWAVEFORMATEX* pFormat;                               // 0x58 (set to Format by the constructor)
    uint8_t unk60[0x24];                                        // 0x60
    uint32_t uiPacketCount;                                     // 0x84 (xWMA packet count)
    uint8_t unk88[0x38];                                        // 0x88
    const uint32_t* pDecodedPacketCumulativeBytes;              // 0xc0
    uint32_t uiAudioBytes;                                      // 0xc8
    const uint8_t* pAudioData;                                  // 0xd0
    uint32_t eAsyncState;                                             // 0xd8
};

static_assert(offsetof(BSXAudio2DataSrc, pFormat) == 0x58, "pFormat");
static_assert(offsetof(BSXAudio2DataSrc, uiPacketCount) == 0x84, "uiPacketCount");
static_assert(offsetof(BSXAudio2DataSrc, pDecodedPacketCumulativeBytes) == 0xc0, "pDecodedPacketCumulativeBytes");
static_assert(offsetof(BSXAudio2DataSrc, uiAudioBytes) == 0xc8, "uiAudioBytes");
static_assert(offsetof(BSXAudio2DataSrc, pAudioData) == 0xd0, "pAudioData");


struct BSXAudio2StreamEvent;

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;

template<> class BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSXAudio2StreamState* pPtr;   // 0x0
};

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual bool StartAsyncOpen();                               // BSGameSound 0x30
    virtual bool HandleExternalOpen();                           // BSGameSound 0x48
    virtual bool Prepare();                                      // BSGameSound 0x50
    virtual void Copy(BSGameSound* apTarget, bool abForClone);   // BSGameSound 0x58
    virtual void UpdateEmitterPosition();                        // BSGameSound 0x60
    virtual bool Update();                                       // BSGameSound 0x68
    virtual void UpdateFrequency();                              // BSGameSound 0x70
    virtual void SeekForClone(const BSGameSound& arOther);       // BSGameSound 0x88
    virtual void PlayImpl();                                     // BSGameSound 0x90
    virtual void StopImpl(bool abFade);                          // BSGameSound 0xa0
    virtual void StartSyncedPlaybackImpl(BSGameSound& arOther);  // BSGameSound 0xa8
    virtual void OutputModelChangedImpl();                       // BSGameSound 0x00
    virtual void RecalcAttenuationCurveImpl();                   // BSGameSound 0xc0
    virtual void DoApplyEffectChain();                           // BSGameSound 0xc8
    virtual void DoApplyReverbIndex();                           // BSGameSound 0xd0
    virtual void SetEmitterPositionImpl(const NiPoint3& arPos);  // BSGameSound 0xd8

    // IXAudio2VoiceCallback
    virtual void OnVoiceProcessingPassStart();                   // 0x00
    virtual void OnVoiceProcessingPassEnd();                     // 0x08
    virtual void OnStreamEnd();                                  // 0x10
    virtual void OnBufferStart(void* apBufferContext);           // 0x18
    virtual void OnBufferEnd(void* apBufferContext);             // 0x20
    virtual void OnLoopEnd(void* apBufferContext);               // 0x28
    virtual void OnVoiceError(void* apBufferContext, HRESULT ahrError); // 0x30

    virtual ~BSXAudio2GameSound();

private:
    void InitialSubmit();
    void SubmitBuffer();

public:


    X3DAUDIO_DISTANCE_CURVE Curve;                               // 0xd8 (216)
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];             // 0xe4 (228)
    uint8_t unk144[0xdc];                                        // 0x144 (DSPSettings, Emitter, Cone)
    IXAudio2SourceVoice* pSourceVoice;                           // 0x220 (544)
    BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState; // 0x228 (552)
    unsigned __int64 uiLastPositionUpdate;                       // 0x230 (560)
    int iNetSamplesAtStart;                                      // 0x238 (568)
    int iSeekSampleOffset;                                       // 0x23c (572)
    unsigned int uiPacketsSubmitted;                             // 0x240 (576)
    unsigned short usPacketsInQueue;                             // 0x244 (580)
};

static_assert(sizeof(BSXAudio2GameSound) == 584, "BSXAudio2GameSound size");
static_assert(offsetof(BSXAudio2GameSound, pSourceVoice) == 544, "pSourceVoice");
static_assert(offsetof(BSXAudio2GameSound, spStreamState) == 552, "spStreamState");
static_assert(offsetof(BSXAudio2GameSound, iSeekSampleOffset) == 572, "iSeekSampleOffset");
static_assert(offsetof(BSXAudio2GameSound, uiPacketsSubmitted) == 576, "uiPacketsSubmitted");
static_assert(offsetof(BSXAudio2GameSound, usPacketsInQueue) == 580, "usPacketsInQueue");

// src: PC_PDB_2019 0x141afc590
// Q14: the buffer work sits in an inlined member of its own. The original's early return is a tail call to ResetStream,
// and the compiler only keeps a tail call in a function whose own locals never have their address passed to a call the
// body of which it cannot see (the buffers' addresses go to GetLoopPoints and SubmitSourceBuffer here).
__forceinline void BSXAudio2GameSound::SubmitBuffer()
{
    BSXAudio2DataSrc* pDataSource = (BSXAudio2DataSrc*)spSource;
    const XAUDIO2_BUFFER_WMA* pWmaBuffer = nullptr;
    XAUDIO2_BUFFER submissionBuffer = { 0 };
    unsigned int uiloopStart;
    unsigned int uiloopEnd;

    submissionBuffer.pAudioData = pDataSource->pAudioData;
    submissionBuffer.Flags = XAUDIO2_END_OF_STREAM;
    submissionBuffer.AudioBytes = pDataSource->uiAudioBytes;

    submissionBuffer.PlayBegin = pDataSource->GetPlayBegin();
    if (iSeekSampleOffset != -1)
    {
        submissionBuffer.PlayBegin += iSeekSampleOffset;
        iSeekSampleOffset = -1;
    }
    submissionBuffer.PlayLength = 0;

    if (uiSoundTypeFlags & kTypeFlag_11 || uiSoundTypeFlags & kTypeFlag_13 || uiSoundTypeFlags & kTypeFlag_12)
    {
        ((BSXAudio2DataSrc*)spSource)->GetLoopPoints(uiloopStart, uiloopEnd);
        if (submissionBuffer.PlayBegin < uiloopEnd)
        {
            submissionBuffer.LoopBegin = uiloopStart;
            submissionBuffer.LoopLength = uiloopEnd - uiloopStart;
            submissionBuffer.LoopCount = XAUDIO2_LOOP_INFINITE;
        }
    }

    bool bSubmitted = false;
    if (pSourceVoice)
    {
        XAUDIO2_BUFFER_WMA wmaBuffer = { 0 };
        // Q14: the format tag on the left of the compare, and the packet data read through a pointer of its own below.
        if (WAVE_FORMAT_WMAUDIO2 == pDataSource->pFormat->wFormatTag && ((BSXAudio2DataSrc*)spSource)->uiPacketCount > 0 && ((BSXAudio2DataSrc*)spSource)->Format.nBlockAlign != 0)
        {
            BSXAudio2DataSrc* pSrc = (BSXAudio2DataSrc*)spSource;
            pWmaBuffer = &wmaBuffer;
            wmaBuffer.PacketCount = pDataSource->uiAudioBytes / pSrc->Format.nBlockAlign;
            wmaBuffer.pDecodedPacketCumulativeBytes = pSrc->pDecodedPacketCumulativeBytes;
        }

        bSubmitted = SUCCEEDED(pSourceVoice->SubmitSourceBuffer(&submissionBuffer, pWmaBuffer));
        if (bSubmitted)
        {
            ++usPacketsInQueue;
            ++uiPacketsSubmitted;
        }
    }

    if (!bSubmitted)
        OpenResult(false);
}

void BSXAudio2GameSound::InitialSubmit()
{
    BSXAudio2DataSrc* pDataSource = (BSXAudio2DataSrc*)spSource;
    const bool bStreamed = ((pDataSource->uiFlags >> 25) & 1) != 0;
    if (bStreamed)
    {
        spStreamState.pPtr->ResetStream();
        return;
    }

    SubmitBuffer();
}
