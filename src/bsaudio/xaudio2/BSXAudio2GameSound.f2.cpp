// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSAudio.h"
#include "types/X3DAUDIO_CONE.h"
#include "types/BSAudioDataSrcBase.h"
#include "shared/BSISoundCategory.h"
#include "types/IXAudio2SourceVoice.h"
#include "types/WAVEFORMATEXTENSIBLE.h"
#include "types/IXAudio2VoiceCallback.h"
#include "types/X3DAUDIO_DISTANCE_CURVE_POINT.h"
#include "types/X3DAUDIO_DISTANCE_CURVE.h"
#include "shared/BSIAudioEffectChain.h"
#include "types/X3DAUDIO_LISTENER.h"

// @f4 0x141afb760  bsaudio/xaudio2/BSXAudio2GameSound.cpp:815
#pragma push_macro("X3DAUDIO_PI")
namespace ns_BSXAudio2GameSound_UpdateEmitterPosition {
// BSXAudio2GameSound::UpdateEmitterPosition, virtual slot 12 of BSGameSound
// src: PC_PDB_2019 0x141afb760

// ---- X3DAudio / XAudio2 declarations (x3daudio1_7, xaudio2_7) ----

#pragma pack(push, 1)
struct _D3DVECTOR
{
    float x;
    float y;
    float z;
};

struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    unsigned int SrcChannelCount;
    unsigned int DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
};

struct X3DAUDIO_EMITTER
{
    X3DAUDIO_CONE* pCone;
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    unsigned int ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLfeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLpfCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};

struct X3DAUDIO_LISTENER
{
    void* pCone;
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
};

struct X3DAUDIO_HANDLE
{
    unsigned char Instance[20];
};

#pragma pack(pop)
#define X3DAUDIO_PI 3.141592654f

enum
{
    X3DAUDIO_CALCULATE_MATRIX = 0x01,
    X3DAUDIO_CALCULATE_DELAY = 0x02,
    X3DAUDIO_CALCULATE_LPF_DIRECT = 0x04,
    X3DAUDIO_CALCULATE_LPF_REVERB = 0x08,
    X3DAUDIO_CALCULATE_REVERB = 0x10,
    X3DAUDIO_CALCULATE_DOPPLER = 0x20
};

extern "C" __declspec(dllimport) void X3DAudioCalculate(const X3DAUDIO_HANDLE* pInstance,
                                                       const X3DAUDIO_LISTENER* pListener,
                                                       const X3DAUDIO_EMITTER* pEmitter,
                                                       unsigned int Flags,
                                                       X3DAUDIO_DSP_SETTINGS* pDSPSettings);

enum XAUDIO2_FILTER_TYPE
{
    LowPassFilter,
    BandPassFilter,
    HighPassFilter,
    NotchFilter
};

struct XAUDIO2_FILTER_PARAMETERS
{
    XAUDIO2_FILTER_TYPE Type;
    float Frequency;
    float OneOverQ;
};

class IXAudio2Voice
{
public:
    virtual void GetVoiceDetails(void* pVoiceDetails) = 0;
    virtual void SetOutputVoices(const void* pSendList) = 0;
    virtual void SetEffectChain(const void* pEffectChain) = 0;
    virtual void EnableEffect(unsigned int EffectIndex, unsigned int OperationSet) = 0;
    virtual void DisableEffect(unsigned int EffectIndex, unsigned int OperationSet) = 0;
    virtual void GetEffectState(unsigned int EffectIndex, int* pEnabled) = 0;
    virtual void SetEffectParameters(unsigned int EffectIndex, const void* pParameters,
                                     unsigned int ParametersByteSize, unsigned int OperationSet) = 0;
    virtual void GetEffectParameters(unsigned int EffectIndex, void* pParameters,
                                     unsigned int ParametersByteSize) = 0;
    virtual void SetFilterParameters(const void* pFilterParameters, unsigned int OperationSet) = 0;
    virtual void GetFilterParameters(void* pFilterParameters) = 0;
    virtual void SetOutputFilterParameters(IXAudio2Voice* pDestinationVoice,
                                           const XAUDIO2_FILTER_PARAMETERS* pFilterParameters,
                                           unsigned int OperationSet) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice* pDestinationVoice,
                                           XAUDIO2_FILTER_PARAMETERS* pFilterParameters) = 0;
    virtual void SetVolume(float Volume, unsigned int OperationSet) = 0;
    virtual void GetVolume(float* pVolume) = 0;
    virtual void SetChannelVolumes(unsigned int Channels, const float* pVolumes,
                                   unsigned int OperationSet) = 0;
    virtual void GetChannelVolumes(unsigned int Channels, float* pVolumes) = 0;
    virtual void SetOutputMatrix(IXAudio2Voice* pDestinationVoice, unsigned int SourceChannels,
                                 unsigned int DestinationChannels, const float* pLevelMatrix,
                                 unsigned int OperationSet) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice* pDestinationVoice, unsigned int SourceChannels,
                                 unsigned int DestinationChannels, float* pLevelMatrix) = 0;
    virtual void DestroyVoice() = 0;
};

struct IXAudio2SourceVoice : public IXAudio2Voice
{
};

struct IXAudio2MasteringVoice : public IXAudio2Voice
{
};

// ---- the sound output model and its attenuation curve ----

struct BSTObjectArenaAttenuationCurve;

struct BSIAttenuationCharacteristics
{
    virtual ~BSIAttenuationCharacteristics();
    virtual float GetMaxDistance();
    virtual void GetAttenCurve(BSTObjectArenaAttenuationCurve* pAttenCurve);
    virtual float GetVolumeFromDistance(float afDistance);
};

struct BSISoundOutputModel
{
    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF();
    virtual bool DoGetHasSpeakerBias();
    virtual bool DoGetSpeakerBias(unsigned int uiSrcChannel, unsigned int uiDstChannel,
                                  float (*pafSpeakerBias)[8]);
    virtual bool DoGetAttenuatesWithDistance();
    virtual bool DoGetUseDoppler();
    virtual bool DoGetUseSoSDelay();
    virtual bool DoGetAudibility(float afDistance);
    virtual unsigned int DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* DoGetAttenuation();
    virtual float DoGetReverbSendLevel();
    virtual bool DoGetSupportsMonitor(unsigned int uiMonitorID);
};

// ---- the sound being played: BSGameSound and the XAudio2 implementation ----
struct BSAudioMonitorRequest
{
    float fSendLevel;
    unsigned short usMonitorID;
};

// BSTSmallArray<BSAudioMonitor::Request,3>: the allocator (capacity, top bit set while the inline buffer is
// in use, and the buffer of three items) followed by the item count
struct BSAudioMonitorRequestArray
{
    unsigned int uiAllocSize;
    union
    {
        unsigned char InternalA[24];
        void* pExternal;
    } Buffer;
    unsigned int iSize;

    BSAudioMonitorRequest* QBuffer()
    {
        if (uiAllocSize & 0x80000000)
            return reinterpret_cast<BSAudioMonitorRequest*>(Buffer.InternalA);
        return static_cast<BSAudioMonitorRequest*>(Buffer.pExternal);
    }
    BSAudioMonitorRequest* begin()
    {
        if (iSize == 0)
            return 0;
        return QBuffer();
    }
    BSAudioMonitorRequest* end()
    {
        if (iSize == 0)
            return 0;
        return QBuffer() + iSize;
    }
};


// BSAudioDataSrc<BSXAudio2DataSrc> on top of the reference-counted base
struct BSAudioDataSrc : BSAudioDataSrcBase
{
    void* spAsyncStream;
    void* pExtPayload;
};

struct XAudio2CompatibleFormat
{
    unsigned short wFormatTag;
    unsigned short nChannels;
};

struct BSXAudio2DataSrc : BSAudioDataSrc
{
    XAudio2CompatibleFormat XA2Format;
};

// The sound objects are 4-byte aligned: their members leave no room for 8-byte padding.
#pragma pack(push, 4)

class BSGameSound
{
public:
    BSAudioMonitorRequestArray MonitorsA;
    unsigned char pad_30[0x38];
    BSXAudio2DataSrc* spSource;
    BSISoundCategory* pCategory;
    BSISoundOutputModel* pOutputModel;
    unsigned char pad_80[0x14];
    unsigned int uiSoundTypeLow : 15;
    unsigned int bProtected : 1;
    unsigned int uiSoundTypeHigh : 16;
    unsigned int uiStateFlags;
    unsigned char pad_9C[0x8];
    float fCurrentVolume;
    float fDistanceToListener;
    unsigned char pad_AC[0xC];
    unsigned short usDistanceAttenuation;
    unsigned char pad_BA[0x6];
    unsigned char ucReverbIndex;

    virtual void UpdateEmitterPosition();

    bool Is3DSound() const;
    bool Is2DRadiusSound() const;
    float GetMaxDistance() const;
    void SetVolume(float afNewVolume);

protected:
    float CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const;
    void Set2DAttenuation();
};

class BSXAudio2Audio
{
public:
    void** __vftable;
    X3DAUDIO_LISTENER* pListener;
    unsigned int uiOutputChannels;
    bool bInitialized;
    unsigned char pad_15[3];
    X3DAUDIO_HANDLE X3DInstance;

    IXAudio2MasteringVoice* QMasteringVoice(bool aProtected) const;
    void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, unsigned int auiInChannels, unsigned int auiMonitorID,
                               float afSendLevel, bool aProtected);
};

class BSXAudio2GameSound : public BSGameSound
{
public:
    unsigned char pad_C4[0x80];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    unsigned char pad_16C[0x10];
    X3DAUDIO_EMITTER Emitter;
    unsigned char pad_1F4[0x2C];
    IXAudio2SourceVoice* pSourceVoice;

    virtual void UpdateEmitterPosition();
};

#pragma pack(pop)

// ---- the rest of the audio code and the engine globals this function uses ----

void BSXAudio2Audio_SetReverbSendOnVoice(BSXAudio2Audio* pAudio, IXAudio2SourceVoice* apVoice, unsigned short auiVoiceChannelsC,
                   float afSendLevelC, unsigned char aucDesiredReverb, bool aProtected);


extern BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern X3DAUDIO_LISTENER* BSXAudio2GameSound_pXAudioListener;
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

// src: PC_PDB_2019 0x141afb760
void BSXAudio2GameSound::UpdateEmitterPosition()
{
    if ((Is3DSound() || Is2DRadiusSound()) && pSourceVoice && (bool)((uiStateFlags >> 5) & 1))
    {
        float maxDistance = GetMaxDistance();
        NiPoint3 effectivePos;
        effectivePos.x = NiPoint3_ZERO;
        effectivePos.y = NiPoint3_ZERO_y;
        effectivePos.z = NiPoint3_ZERO_z;
        NiPoint3 emitterPos;
        emitterPos.x = Emitter.Position.x;
        emitterPos.y = Emitter.Position.z;
        emitterPos.z = Emitter.Position.y;
        float distance = CalcEffectiveDistance(emitterPos, effectivePos);
        fDistanceToListener = distance;

        if (Is3DSound() && DSPSettings.pMatrixCoefficients)
        {
            if (distance >= maxDistance)
            {
                usDistanceAttenuation = 10000;
                SetVolume(fCurrentVolume);
            }
            else
            {
                usDistanceAttenuation = 0;
                SetVolume(fCurrentVolume);
                float dopplerFactor = (&DSPSettings.DopplerFactor)[0]; // Q14: subscript form preserves the original load order.
                _D3DVECTOR savedPosition = Emitter.Position;
                Emitter.Position.x = effectivePos.x;
                Emitter.Position.y = effectivePos.z;
                Emitter.Position.z = effectivePos.y;
                X3DAudioCalculate(&BSXAudio2GameSound_pAudioImplementation->X3DInstance, BSXAudio2GameSound_pXAudioListener, &Emitter,
                                  X3DAUDIO_CALCULATE_MATRIX | X3DAUDIO_CALCULATE_LPF_DIRECT
                                      | X3DAUDIO_CALCULATE_LPF_REVERB | X3DAUDIO_CALCULATE_REVERB
                                      | X3DAUDIO_CALCULATE_DOPPLER,
                                  &DSPSettings);
                Emitter.Position = savedPosition;

                pSourceVoice->SetOutputMatrix(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(bProtected != 0),
                                              DSPSettings.SrcChannelCount, DSPSettings.DstChannelCount,
                                              DSPSettings.pMatrixCoefficients, 0);

                float fReverbSendLevel = pOutputModel->DoGetReverbSendLevel();
                BSXAudio2Audio_SetReverbSendOnVoice(BSXAudio2GameSound_pAudioImplementation, pSourceVoice, spSource->XA2Format.nChannels,
                              fReverbSendLevel * DSPSettings.ReverbLevel, ucReverbIndex,
                              bProtected != 0);

                float fMonitorVolume;
                if (MonitorsA.iSize > 0)
                    fMonitorVolume = pOutputModel->DoGetAttenuation()->GetVolumeFromDistance(distance);
                else
                    fMonitorVolume = 0.0f;

                for (BSAudioMonitorRequest& rMonitor : MonitorsA)
                {
                    float fSendLevel;
                    if (pOutputModel->DoGetSupportsMonitor(rMonitor.usMonitorID))
                        fSendLevel = fMonitorVolume * rMonitor.fSendLevel;
                    else
                        fSendLevel = 0.0f;

                    // Q14: the source and explicit flag conversion preserve the order of the monitor argument loads.
                    BSXAudio2DataSrc* pSrc = spSource;
                    unsigned int id = rMonitor.usMonitorID;
                    bool protect;
                    if (bProtected)
                        protect = true;
                    else
                        protect = false;
                    BSXAudio2GameSound_pAudioImplementation->SetMonitorSendOnVoice(pSourceVoice, pSrc->XA2Format.nChannels,
                                                         id, fSendLevel, protect);
                }

                XAUDIO2_FILTER_PARAMETERS filterParametersDirectC = {
                    LowPassFilter, 2.0f * sinf(X3DAUDIO_PI / 6.0f * DSPSettings.LPFDirectCoefficient), 1.0f};
                pSourceVoice->SetOutputFilterParameters(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(bProtected != 0),
                                                        &filterParametersDirectC, 0);

                if (pOutputModel && pOutputModel->DoGetUseDoppler() && dopplerFactor != DSPSettings.DopplerFactor)
                    uiStateFlags |= 0x8000;
            }
        }
        else if (Is2DRadiusSound())
        {
            Set2DAttenuation();
        }

        SetVolume(fCurrentVolume);
    }
}
}   // namespace ns_BSXAudio2GameSound_UpdateEmitterPosition
#pragma pop_macro("X3DAUDIO_PI")

// @f4 0x141afbc90  bsaudio/xaudio2/BSXAudio2GameSound.cpp:1076
namespace ns_BSXAudio2GameSound_DoApplyFrequency {
// Largest and smallest frequency ratios passed to the source voice.
extern const float real_40000000;
extern const float real_3a800000;

// BSGameSound: base frequency of the sound (output model and static modifiers).
float BSGameSound_UpdateFrequencyModifier(void* sound);


// Object at +0x78; slot 5 tells whether its doppler/pitch factor applies.
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual bool IsActive();
};

// src: RTTI (BSXAudio2GameSound vtable slot 14); reasoned name: pushes the frequency ratio to the voice
class BSXAudio2GameSound
{
public:
    virtual void UpdateFrequency();

    uint8_t unk008[0x78 - 0x08];
    BSISoundOutputModel* pitchSource;  // 078
    uint8_t unk080[0xAC - 0x80];
    float frequencyModifier;          // 0AC
    uint8_t unk0B0[0x168 - 0xB0];
    float dopplerFactor;              // 168
    uint8_t unk16C[0x220 - 0x16C];
    IXAudio2SourceVoice* sourceVoice; // 220
};

void BSXAudio2GameSound::UpdateFrequency()
{
    if (sourceVoice)
    {
        float ratio = BSGameSound_UpdateFrequencyModifier(this) * frequencyModifier;
        if (pitchSource && pitchSource->IsActive() && dopplerFactor > 0.0f)
        {
            ratio *= dopplerFactor;
        }
        if (ratio > real_40000000)
        {
            ratio = real_40000000;
        }
        else if (ratio < real_3a800000)
        {
            ratio = real_3a800000;
        }
        sourceVoice->SetFrequencyRatio(ratio, 0);
    }
}
}   // namespace ns_BSXAudio2GameSound_DoApplyFrequency

// @f4 0x141afd890  bsaudio/xaudio2/BSXAudio2GameSound.cpp:925
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSXAudio2GameSound_SetEmitterPositionImpl {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global array allocation over its memory manager.
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141afd890 (function name and the parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and parameter names, the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

typedef long HRESULT;

class BSXAudio2Audio;
class BSXAudio2DataSrc;
class BSXAudio2StreamState;
class BSGameSound;
class BSISoundOutputModel;
struct BSXAudio2StreamEvent;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x1400fccb0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};


// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr and the assignment of a pointer); src:
// PC_PDB_2019 0x141affab0 (the assignment over BSXAudio2StreamState)
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class, members)
struct tWAVEFORMATEX
{
    unsigned short wFormatTag;
    unsigned short nChannels;
    unsigned long nSamplesPerSec;
    unsigned long nAvgBytesPerSec;
    unsigned short nBlockAlign;
    unsigned short wBitsPerSample;
    unsigned short cbSize;
};

struct _GUID
{
    unsigned int Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};


// src: PDB 1.10.155 (struct XMA2WAVEFORMATEX: the members at their offsets and the size, 0x34)
struct XMA2WAVEFORMATEX
{
    tWAVEFORMATEX wfx;
    unsigned short NumStreams;
    unsigned long ChannelMask;
    unsigned long SamplesEncoded;
    unsigned long BytesPerBlock;
    unsigned long PlayBegin;
    unsigned long PlayLength;
    unsigned long LoopBegin;
    unsigned long LoopLength;
    unsigned char LoopCount;
    unsigned char EncoderVersion;
    unsigned short BlockCount;
};

namespace RiffFile
{
    // src: PDB 1.10.155 (union XAudio2CompatibleFormat: its members and the size, 0x34)
    union XAudio2CompatibleFormat
    {
        WAVEFORMATEXTENSIBLE WavFmt;
        XMA2WAVEFORMATEX XMA2Fmt;
    };

    // src: PDB 1.10.155 (struct RiffMetaData: the members at their offsets and the size, 0x40)
    struct RiffMetaData
    {
        XAudio2CompatibleFormat& rFormatData;
        unsigned char unknown008[0x18];
        unsigned int uiDataIndex;
        unsigned int uiDataSize;
        unsigned int uiDPDSIndex;
        unsigned int uiDPDSPackets;
        unsigned int uiPCMLoopBegin;
        unsigned int uiPCMLoopEnd;
        unsigned int uiFlags;
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

// src: PDB 1.10.155 (enumeration BSAudioDataSrcBase::SourceFlags)
class BSAudioDataSrcBase : public BSIntrusiveRefCounted
{
public:
    enum SourceFlags
    {
        SAMPLE = 0x1000000,
        STREAM = 0x2000000,
        CONTAINS_INTERIOR_LOOP = 0x4000000
    };

    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetStorageSize() const = 0;
    virtual unsigned int GetDurationMS() const = 0;
    virtual unsigned int GetDecayMS() const = 0;

    bool QIsStream() const { return (uiFlags & STREAM) != 0; }

    unsigned int uiFlags; // c
};

// src: PDB 1.10.155 (class BSAudioMonitor and its nested Request)
class BSAudioMonitor
{
public:
    class Request
    {
    public:
        Request();
        Request(unsigned int, float);

        float fSendLevel;
        unsigned short usMonitorID;
        unsigned short unknown006;
    };
};

// src: PDB 1.10.155 (class template BSTSmallArray over its array base; the size of this instance, 0x28, comes from
// the heap allocator core and the array base the PDB lists for it)
template <class T, unsigned int ItemCount> class BSTSmallArray
{
public:
    BSTSmallArray();
    ~BSTSmallArray();

    unsigned char unknown000[0x28];
};



// src: PDB 1.10.155 (class template BSAudioDataSrc over BSAudioDataSrcBase; the size, 0x20)
template <class T> class BSAudioDataSrc : public BSAudioDataSrcBase
{
public:
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (class BSXAudio2DataSrc over BSAudioDataSrc<BSXAudio2DataSrc>; its members at their offsets and
// the size, 0xe0)
class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct StreamPacket : public BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization; // 04
        unsigned int uiDataOffset;                // 08
        unsigned int uiFlags;                     // 0c
        unsigned int uiReleasesQueued;            // 10
        unsigned int uiSubmitOrdinal;             // 14
        unsigned int pDPDSPackets[70];            // 18
        unsigned char pPlaybackBuffer[65536];     // 130
        unsigned char unknown10130[0x28];         // 10130 (the packet aligned buffer)
    };

    virtual ~BSXAudio2DataSrc();
    virtual unsigned int GetStorageSize() const;
    virtual unsigned int GetDurationMS() const;
    virtual unsigned int GetDecayMS() const;

    const RiffFile::XAudio2CompatibleFormat& QFormat() const { return XA2Format; }
    unsigned int QSourceChannels() const { return XA2Format.WavFmt.Format.nChannels; }

    RiffFile::XAudio2CompatibleFormat XA2Format; // 20
    RiffFile::RiffMetaData RiffData;             // 58
    unsigned char unknown098[0x28];              // 98 (the packet aligned buffer)
    unsigned int* pDPDSArray;                    // c0
    unsigned char unknown0c8[0x10];              // c8 (the lead sound buffer)
    unsigned int eAsyncState;                    // d8
    unsigned int unknown0dc;
};


// src: PDB 1.10.155 (class BSXAudio2StreamState over its intrusive base and the event source; its members at their
// offsets and the size, 0x98)
class BSXAudio2StreamState : public BSIntrusiveRefCounted, public BSTEventSource<BSXAudio2StreamEvent>
{
public:
    // src: PC_PDB_2019 0x141af7180 (the constructor and its parameters)
    BSXAudio2StreamState(BSXAudio2DataSrc& arDataSrc, bool abIsLooping);
    ~BSXAudio2StreamState();

    // BSXAudio2StreamState::RegisterForStreamEvents (src: PDB 1.10.155): the shared map has no name at this address.
    void BSXAudio2StreamState_RegisterForStreamEvents(BSTEventSink<BSXAudio2StreamEvent>* apSink);

    BSXAudio2DataSrc::StreamPacket* pStreamPacketA[3]; // 60 (declared through the nested type below)
    BSXAudio2DataSrc& rDataSrc;                        // 78
    unsigned int uiCurrentDataOffset;                  // 80
    int iDesiredDataOffset;                            // 84
    unsigned int uiLoopStartDataOffset;                // 88
    unsigned int uiLoopEndDataOffset;                  // 8c
    unsigned int uiSubmitOrdinal;                    // 90
    unsigned char LoopState;                           // 94
    char cActivePacketIndex;                           // 95
    bool bResetQueued;                                 // 96
    bool bStopped;                                     // 97
};



#pragma pack(push, 1)
#pragma pack(pop)

#pragma pack(push, 1)
// src: PDB 1.10.155 (struct X3DAUDIO_DSP_SETTINGS: its members at their offsets and the size, 0x38)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    unsigned int SrcChannelCount;
    unsigned int DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};


struct _D3DVECTOR
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (struct X3DAUDIO_EMITTER: its members at their offsets and the size, 0x80)
struct X3DAUDIO_EMITTER
{
    X3DAUDIO_CONE* pCone;
    _D3DVECTOR OrientFront;
    _D3DVECTOR OrientTop;
    _D3DVECTOR Position;
    _D3DVECTOR Velocity;
    float InnerRadius;
    float InnerRadiusAngle;
    unsigned int ChannelCount;
    float ChannelRadius;
    float* pChannelAzimuths;
    X3DAUDIO_DISTANCE_CURVE* pVolumeCurve;
    X3DAUDIO_DISTANCE_CURVE* pLFECurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFDirectCurve;
    X3DAUDIO_DISTANCE_CURVE* pLPFReverbCurve;
    X3DAUDIO_DISTANCE_CURVE* pReverbCurve;
    float CurveDistanceScaler;
    float DopplerScaler;
};
#pragma pack(pop)



// src: PDB 1.10.155 (class BSISoundOutputModel: virtual slots 0 to 15 and GetUseDoppler; the size, 0x8)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual bool DoGetUsesHRTF() const = 0;
    virtual bool DoGetHasSpeakerBias() const = 0;
    virtual bool DoGetSpeakerBias(unsigned int, float (&)[8]) const = 0;
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetUseDoppler() const = 0;
    virtual bool DoGetUseSoSDelay() const = 0;
    virtual bool DoGetAudibility(float) const = 0;
    virtual unsigned int DoGetSupportedInputChannels() const = 0;
    virtual const void* DoGetAttenuation() const = 0;
    virtual float DoGetReverbSendLevel() const = 0;
    virtual bool DoGetSupportsMonitor(unsigned int) const = 0;
    virtual unsigned short DoGetStaticAttenuation() const = 0;
    virtual const void* DoGetEffectChain() const = 0;
    virtual const char* DoGetDebugID() const = 0;
    virtual bool DoGetTryPlayThroughController() const = 0;

    bool GetUseDoppler() const { return DoGetUseDoppler(); }
};

// src: PDB 1.10.155 (class BSAudioManager: QInstance and GetListenerPosition, the two instances this unit calls)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& QInstance();
    // BSAudioManager::GetListenerPosition (src: PDB 1.10.155): the shared map has no name at this address.
    const NiPoint3& GetListenerPosition() const;
};

// BSXAudio2GameSound::pXAudioListener (src: PDB 1.10.155), a static the shared map does not name, read through
// its address
extern X3DAUDIO_LISTENER* BSXAudio2GameSound_pXAudioListener;

// fSecondsPerMillisecondC (src: PDB 1.10.155), a constant the shared map does not name, read through its address
extern const float fSecondsPerMillisecondC_BSXAudio2GameSound;

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();


// src: PDB 1.10.155 (class BSXAudio2Audio over BSAudio; the size, 0x30)
class BSXAudio2Audio : public BSAudio
{
public:
    // src: PC_PDB_2019 0x141af1380 (GetCompatableSourceVoice and its parameters)
    IXAudio2SourceVoice* GetCompatableSourceVoice(const tWAVEFORMATEX* apFormat,
                                                  const BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitorsA,
                                                  IXAudio2VoiceCallback* apCallbackInterface, bool abMusicVoice,
                                                  unsigned char aucDesiredReverb, bool aProtected);

    unsigned char X3DInstance[20]; // 18
};

// BSXAudio2GameSound::pAudioImplementation (src: PDB 1.10.155), a static the shared map does not name, read through
// its address
extern BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;

// src: PDB 1.10.155 (class BSGameSound: virtual slots 0 to 28, the flag accessors the code uses, its members at
// their offsets and the size, 0xc8; untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound* apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound* apToCopy, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound&) = 0;
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3&) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3&) const = 0;

    bool IsMusic() const { return (uiSoundTypeFlags >> 5) & 1; }
    bool QProtectedOutput() const { return (uiSoundTypeFlags >> 15) & 1; }
    bool IsLoopingSound() const
    {
        return ((uiSoundTypeFlags >> 11) & 1) || ((uiSoundTypeFlags >> 13) & 1) || ((uiSoundTypeFlags >> 12) & 1);
    }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    unsigned char GetReverbIndex() const { return ucReverbIndex; }

protected:
    // src: PC_PDB_2019 0x141aeeaf0 (OpenResult and its parameter)
    bool OpenResult(bool abResult);

public:
    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA; // 08
    unsigned char unknown030[0x38];
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource; // 68
    const BSISoundCategory* pCategory;               // 70
    const BSISoundOutputModel* pOutputModel;   // 78
    const BSIAudioEffectChain* pEffectChain;            // 80
    unsigned __int64 uiLastPositionSetTime;   // 88
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

// src: PDB 1.10.155 (class BSXAudio2GameSound over BSGameSound, IXAudio2VoiceCallback and
// BSTEventSink<BSXAudio2StreamEvent>; its members at their offsets and the size, 0x248)
class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
public:
    virtual ~BSXAudio2GameSound();
    virtual void OutputModelChangedImpl();
    virtual bool IsSeeking() const;
    virtual unsigned int GetCurrentPlaybackPosition() const;
    virtual bool SyncOpen();
    virtual bool StartAsyncOpen();
    virtual bool TestAsyncOpenReady();
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void UpdateEmitterPosition();
    virtual void Seek(unsigned int auiMilliseconds);
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound& arSrcSound);
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool abImmediate);
    virtual void StartSyncedPlaybackImpl(BSGameSound& arBossSound);
    virtual void StopSyncedPlaybackImpl(BSGameSound&);
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3&);
    virtual void GetEmitterPositionImpl(NiPoint3&) const;

    virtual void OnVoiceProcessingPassStart(unsigned int);
    virtual void OnVoiceProcessingPassEnd();
    virtual void OnStreamEnd();
    virtual void OnBufferStart(void*);
    virtual void OnBufferEnd(void*);
    virtual void OnLoopEnd(void*);
    virtual void OnVoiceError(void*, HRESULT);
    virtual BSEventNotifyControl ProcessEvent(const BSXAudio2StreamEvent& arEvent,
                                              BSTEventSource<BSXAudio2StreamEvent>* apSource);

    BSXAudio2DataSrc* QSrc() { return static_cast<BSXAudio2DataSrc*>(spSource.GetPtr()); }
    const BSXAudio2DataSrc* QSrc() const { return static_cast<const BSXAudio2DataSrc*>(spSource.GetPtr()); }
    bool QStreamDriver() const { return QSrc()->QIsStream() && !spStreamState; }

    X3DAUDIO_DISTANCE_CURVE Curve;                  // d8
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12]; // e4
    X3DAUDIO_DSP_SETTINGS DSPSettings;              // 144
    X3DAUDIO_EMITTER Emitter;                       // 17c
    X3DAUDIO_CONE Cone;                             // 1fc
    IXAudio2SourceVoice* pSourceVoice;              // 220
    BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState; // 228
    unsigned __int64 uiLastPositionUpdate;          // 230
    int iNetSamplesAtStart;                         // 238
    int iSeekSampleOffset;                          // 23c
    unsigned int uiPacketsSubmitted;                // 240
    unsigned short usPacketsInQueue;                // 244
    unsigned short unknown246;
};


// src: PC_PDB_2019 0x141afd890
void BSXAudio2GameSound::SetEmitterPositionImpl(const NiPoint3& arPosition)
{
    unsigned __int64 uiTick = GetTickCount64();
    float fOldPositionX = Emitter.Position.x;
    float fOldPositionY = Emitter.Position.y;
    float fOldPositionZ = Emitter.Position.z;

    float fDistance;
    if ((uiSoundTypeFlags & (1 << 10)) != 0 || ((uiSoundTypeFlags & 2) != 0 && (uiSoundTypeFlags & 4) == 0))
    {
        const X3DAUDIO_LISTENER* pListener = BSXAudio2GameSound_pXAudioListener;
        fDistance = 69.99f;
        memcpy(&Emitter.Position, &pListener->Position, sizeof(Emitter.Position));
    }
    else
    {
        Emitter.Position.x = arPosition.x;
        Emitter.Position.y = arPosition.z;
        Emitter.Position.z = arPosition.y;

        fDistance = (arPosition - BSAudioManager::QInstance().GetListenerPosition()).Length();
    }
    fDistanceToListener = fDistance;

    // Q14: whether a position was already set, kept for the bytes (502 B with it, 497 B without it in the same branch shape; the PDB lists no such local)
    bool bPositionSet = ((uiStateFlags >> 5) & 1) != 0;
    if (!bPositionSet)
    {
        uiStateFlags |= (1 << 5);
        UpdateEmitterPosition();
    }
    else if (pOutputModel && pOutputModel->GetUseDoppler())
    {
        float fElapsedSeconds = (float)(uiTick - uiLastPositionSetTime) * fSecondsPerMillisecondC_BSXAudio2GameSound;
        if (fElapsedSeconds > 0.0f)
        {
            NiPoint3 kNewVelocity = NiPoint3(Emitter.Position.x, Emitter.Position.y, Emitter.Position.z) - NiPoint3(fOldPositionX, fOldPositionY, fOldPositionZ);
            kNewVelocity *= 1.0f / fElapsedSeconds;
            kNewVelocity += NiPoint3(Emitter.Velocity.x, Emitter.Velocity.y, Emitter.Velocity.z);
            kNewVelocity *= 0.5f;
            Emitter.Velocity.x = kNewVelocity.x;
            Emitter.Velocity.y = kNewVelocity.y;
            Emitter.Velocity.z = kNewVelocity.z;
        }
    }
    uiLastPositionSetTime = uiTick;
}
}   // namespace ns_BSXAudio2GameSound_SetEmitterPositionImpl
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141afdbf0  bsaudio/xaudio2/BSXAudio2GameSound.cpp:483
// src: reasoned; three floats
struct Point {
    float x;
    float y;
    float z;
};

// src: reasoned; true when x and y are zero and z is not. Name unknown.
bool IsCenterOnly(const Point* point)
{
    return point->x == 0.0f && point->y == 0.0f && point->z != 0.0f;
}
