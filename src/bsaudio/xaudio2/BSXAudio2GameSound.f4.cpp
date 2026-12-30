// Functions of bsaudio/xaudio2/BSXAudio2GameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "BSTEventSink.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/IXAudio2SourceVoice.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSIAudioEffectChain.h"
#include "types/IXAudio2VoiceCallback.h"
#include "types/X3DAUDIO_DISTANCE_CURVE_POINT.h"
#include "types/BSXAudio2StreamState.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/IUnknown.h"
#include "types/tWAVEFORMATEX.h"

// @f4 0x141afaf40  bsaudio/xaudio2/BSXAudio2GameSound.cpp:161
namespace ns_BSXAudio2GameSound_SyncOpen {
// src: checked FO4 clone template; target reference-counted object creation and assignment. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Ctor_BSXAudio2DataSrc_ctor{virtual ~Ctor_BSXAudio2DataSrc_ctor();long refs;unsigned fieldC;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;void* f78;void* f80;void* f88;void* f90;void* f98;void* fa0;void* fa8;void* fb0;void* fb8;void* fc0;void* fc8;void* fd0;void* fd8;Ctor_BSXAudio2DataSrc_ctor();bool BSXAudio2DataSrc_DoQueuedSyncOpen(void*);};
struct BSXAudio2GameSound{void* f0;void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;Ctor_BSXAudio2DataSrc_ctor* item;void* f70;void* f78;void* f80;void* f88;void* f90;unsigned flags;void BSGameSound_OpenResult(unsigned);void BSXAudio2GameSound_SyncOpen();};
void BSXAudio2GameSound::BSXAudio2GameSound_SyncOpen(){Tag tag(0x2f);flags|=1;if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Ctor_BSXAudio2DataSrc_ctor),0,false);Ctor_BSXAudio2DataSrc_ctor* next=memory?new(memory)Ctor_BSXAudio2DataSrc_ctor:0;Ctor_BSXAudio2DataSrc_ctor*old=item;if(next!=old){if(next)_InterlockedIncrement(&next->refs);item=next;if(old&&_InterlockedDecrement(&old->refs)==0)delete old;}BSGameSound_OpenResult(item->BSXAudio2DataSrc_DoQueuedSyncOpen(&f48));}
}   // namespace ns_BSXAudio2GameSound_SyncOpen

// @f4 0x141afb020  bsaudio/xaudio2/BSXAudio2GameSound.cpp:179
namespace ns_BSXAudio2GameSound_StartAsyncOpen {
extern __declspec(thread) unsigned etMemContextS;

class ScopedAudioMemoryContext {
    unsigned previous;
public:
    ScopedAudioMemoryContext() : previous(etMemContextS) { etMemContextS = 0x2f; }
    ~ScopedAudioMemoryContext() { etMemContextS = previous; }
};

namespace BSResource {
struct ID { unsigned file, extension, directory; };
}

class BSXAudio2DataSrc {
public:
    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();
    bool DoStartAsyncOpen(const BSResource::ID& id);
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
    void AddRef() { _InterlockedIncrement(&refCount); }
    void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
private:
    long refCount;
    char data[0xe0 - 0xc];
};

class BSGameSound {
public:
    virtual bool StartAsyncOpen();
protected:
    bool OpenResult(bool success);
    char pad08[0x40];
    BSResource::ID resourceID;
    char pad54[0x14];
    BSXAudio2DataSrc* source;
    char pad70[0x28];
    volatile unsigned state;
    enum { Opening = 1, Async = 2 };
};

class BSXAudio2GameSound : public BSGameSound {
public:
    virtual bool StartAsyncOpen();
};

// src: PC_PDB_2019 0x141afb020
bool BSXAudio2GameSound::StartAsyncOpen()
{
    ScopedAudioMemoryContext context;
    BSXAudio2DataSrc* created = new BSXAudio2DataSrc;
    BSXAudio2DataSrc* previous = source;
    if (created != previous) {
        if (created) created->AddRef();
        source = created;
        if (previous) previous->Release();
    }
    if (source && source->DoStartAsyncOpen(resourceID)) {
        // Q14: Update both bits in a snapshot, then publish the state once.
        unsigned next = state;
        next |= Opening;
        next |= Async;
        state = next;
        return true;
    }
    OpenResult(false);
    return false;
}
}   // namespace ns_BSXAudio2GameSound_StartAsyncOpen

// @f4 0x141afb1f0  bsaudio/xaudio2/BSXAudio2GameSound.cpp:233
namespace ns_BSXAudio2GameSound_HandleExternalOpen {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct BSAudioDataSrcBase{virtual void Destroy(unsigned);long count;BSAudioDataSrcBase* BSXAudio2DataSrc_ctor();bool BSXAudio2DataSrc_InitWithExternalData(void*);};
struct ExternalIOInterface{virtual void Slot0();virtual int Load(void*,void**);};struct Manager{char fields[0x1d8];ExternalIOInterface* loader;};Manager* BSAudioManager_QInstance();
struct BSXAudio2GameSound{char fields[0x48];char path[0x20];BSAudioDataSrcBase* entry;void BSGameSound_OpenResult(bool);void BSXAudio2GameSound_HandleExternalOpen();};
void BSXAudio2GameSound::BSXAudio2GameSound_HandleExternalOpen(){Context context(0x2f);bool success=false;void* ppayload=0;Manager* manager=BSAudioManager_QInstance();if(manager->loader&&manager->loader->Load(path,&ppayload)==0){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);BSAudioDataSrcBase* created=0;BSAudioDataSrcBase* memory=(BSAudioDataSrcBase*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0xe0,0,false);if(memory)created=memory->BSXAudio2DataSrc_ctor();BSAudioDataSrcBase* old=entry;if(created!=old){if(created)_InterlockedIncrement(&created->count);entry=created;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}success=entry->BSXAudio2DataSrc_InitWithExternalData(ppayload);}BSGameSound_OpenResult(success);}
}   // namespace ns_BSXAudio2GameSound_HandleExternalOpen

// @f4 0x141afb310  bsaudio/xaudio2/BSXAudio2GameSound.cpp:256
namespace ns_BSXAudio2GameSound_Prepare {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};


struct BSXAudio2StreamEvent;
struct tWAVEFORMATEX {
  unsigned short wFormatTag, nChannels;
};

struct WaveData {
  char header[12];
  unsigned uiFlags;
  char resource[16];
  tWAVEFORMATEX Format;
  bool IsStreaming() const { return (uiFlags >> 25) & 1; }
};

class BSXAudio2StreamState {};

class BSXAudio2DataSrc : public BSXAudio2StreamState {
public:
  // Allocation can return null. Construction runs only on success.
  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  char streamData[0x98];
  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> {
public:
  BSXAudio2StreamState *pPtr;
  const BSTSmartPointer &operator=(BSXAudio2StreamState *);
};

struct MatrixCoefficient {
  float value;
  static void *operator new[](size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS {
  MatrixCoefficient *pMatrixCoefficients;
  float *pDelayTimes;
  unsigned SrcChannelCount, DstChannelCount;
  char settings[32];
};

struct X3DAUDIO_EMITTER {
  char orientation[64];
  unsigned ChannelCount;
  char channelData[60];
};
#pragma pack(pop)
class BSXAudio2Audio {
public:
  char outputState[16];
  unsigned uiChannelCount;
};
extern BSXAudio2Audio *BSXAudio2GameSound_pAudioImplementation;
// The monitor array is passed by address in the third argument.
extern IXAudio2SourceVoice *BSXAudio2Audio_GetCompatableSourceVoice(BSXAudio2Audio *, const tWAVEFORMATEX *, const void *,
                                          IXAudio2VoiceCallback *, bool, unsigned char, bool);
extern void BSXAudio2StreamState_RegisterForStreamEvents(BSXAudio2StreamState *, BSTEventSink<BSXAudio2StreamEvent> *);
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned int GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  virtual bool HandleExternalOpen();
  virtual bool Prepare();
  virtual void Copy(BSGameSound *, bool);
  virtual void UpdateEmitterPosition();
  virtual bool Update();
  virtual void DoApplyFrequency();
  virtual void Seek(unsigned int);
  virtual void WaitForSyncedSeek();
  virtual void SeekForClone(BSGameSound const &);
  virtual void PlayImpl();
  virtual void PauseImpl();
  virtual void StopImpl(bool);
  virtual void StartSyncedPlaybackImpl(BSGameSound &);
  virtual void StopSyncedPlaybackImpl(BSGameSound &);
  virtual void SetVolumeImpl();
  virtual void RecalcAttenuationCurveImpl();
  virtual void DoApplyEffectChain();
  char MonitorsA[0x28];
  char positionData[0x68 - 0x30];
  WaveData *spSource;
  char categoryData[0x94 - 0x70];
  unsigned uiSoundTypeFlags, uiStateFlags;
  char volumeData[0xc0 - 0x9c];
  unsigned char ucReverbIndex;

protected:
  bool OpenResult(bool);
  bool ShouldLoop() const {
    return (uiSoundTypeFlags & (1u << 11)) || (uiSoundTypeFlags & (1u << 13)) ||
           (uiSoundTypeFlags & (1u << 12));
  }
};

class BSXAudio2GameSound : public BSGameSound,
                           public IXAudio2VoiceCallback,
                           public BSTEventSink<BSXAudio2StreamEvent> {
public:
  char Curve[12];
  char pCurvePointsA[96];
  X3DAUDIO_DSP_SETTINGS DSPSettings;
  X3DAUDIO_EMITTER Emitter;
  char Cone[0x220 - 0x1fc];
  IXAudio2SourceVoice *pSourceVoice;
  BSTSmartPointer<BSXAudio2StreamState, BSTSmartPointerIntrusiveRefCount> spStreamState;
  virtual bool Prepare();
};

// src: PC_PDB_2019 0x141afb310
bool BSXAudio2GameSound::Prepare() {
  MemoryContext scope(47);
  DSPSettings.SrcChannelCount = spSource->Format.nChannels;
  DSPSettings.DstChannelCount = BSXAudio2GameSound_pAudioImplementation->uiChannelCount;
  DSPSettings.pMatrixCoefficients =
      new MatrixCoefficient[DSPSettings.SrcChannelCount * DSPSettings.DstChannelCount];
  Emitter.ChannelCount = DSPSettings.SrcChannelCount;

  const tWAVEFORMATEX *format = &spSource->Format;
  const unsigned &soundFlags = uiSoundTypeFlags;
  IXAudio2VoiceCallback *callback = spSource->IsStreaming() ? this : 0;
  pSourceVoice = BSXAudio2Audio_GetCompatableSourceVoice(BSXAudio2GameSound_pAudioImplementation, format, MonitorsA, callback, ((soundFlags >> 5) & 1) != 0,
                               ucReverbIndex, ((soundFlags >> 15) & 1) != 0);
  if (!pSourceVoice) {
    OpenResult(false);
    return false;
  }

  if (spSource->IsStreaming() && !spStreamState.pPtr) {
    spStreamState = new BSXAudio2DataSrc(spSource, ShouldLoop());
    BSXAudio2StreamState_RegisterForStreamEvents(spStreamState.pPtr, this);
    uiStateFlags |= 0x40000;
  }

  OutputModelChangedImpl();
  DoApplyEffectChain();
  uiStateFlags |= 0x10;
  return true;
}
}   // namespace ns_BSXAudio2GameSound_Prepare

// @f4 0x141afd0b0  bsaudio/xaudio2/BSXAudio2GameSound.cpp:715
namespace ns_BSXAudio2GameSound_OutputModelChangedImpl {
struct IXAudio2MasteringVoice;
struct IXAudio2Voice;

struct IXAudio2SourceVoice
{
    virtual void GetVoiceDetails(void* apDetails);
    virtual long SetOutputVoices(const void* apSendList);
    virtual long SetEffectChain(const void* apEffectChain);
    virtual long EnableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual long DisableEffect(uint32_t auiEffectIndex, uint32_t auiOperationSet);
    virtual void GetEffectState(uint32_t auiEffectIndex, int* apEnabled);
    virtual long SetEffectParameters(uint32_t auiEffectIndex, const void* apParameters, uint32_t auiParametersByteSize, uint32_t auiOperationSet);
    virtual long GetEffectParameters(uint32_t auiEffectIndex, void* apParameters, uint32_t auiParametersByteSize);
    virtual long SetFilterParameters(const void* apParameters, uint32_t auiOperationSet);
    virtual void GetFilterParameters(void* apParameters);
    virtual long SetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, const void* apParameters, uint32_t auiOperationSet);
    virtual void GetOutputFilterParameters(IXAudio2Voice* apDestinationVoice, void* apParameters);
    virtual long SetVolume(float afVolume, uint32_t auiOperationSet);
    virtual void GetVolume(float* apVolume);
    virtual long SetChannelVolumes(uint32_t auiChannels, const float* apVolumes, uint32_t auiOperationSet);
    virtual void GetChannelVolumes(uint32_t auiChannels, float* apVolumes);
    virtual long SetOutputMatrix(IXAudio2MasteringVoice* apDestinationVoice, uint32_t auiSourceChannels, uint32_t auiDestinationChannels, const float* apLevelMatrix, uint32_t auiOperationSet);
};

class BSXAudio2Audio
{
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool abNoFilter) const;
    uint32_t QChannelMask() const;
    void SetReverbSendOnVoice(IXAudio2SourceVoice* apVoice, uint16_t auiChannels, float afLevel, uint8_t aucReverb, bool abNoFilter);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice* apVoice, uint32_t auiChannels, uint32_t auiMonitor, float afLevel, bool abNoFilter);
};

extern BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern float* pDefaultMonoOutputMatrix;
extern float* pDefaultStereoOutputMatrix;

struct BSSpeakerPosition
{
    float fData[8];
};

void MixToSpeakerConfig(const BSSpeakerPosition& arPosition, uint32_t auiChannelMask, float* apLevels);

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual bool ReservedSlot01();
    virtual bool QUsesSpatialization() const;
    virtual void GetSpeakerPosition(uint32_t auiChannels, uint32_t auiChannel, BSSpeakerPosition& arPosition) const;
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual float QReverbLevel() const;
    virtual bool QHasMonitor(uint32_t auiMonitor) const;
};

namespace BSAudioMonitor
{
    struct Request
    {
        float fLevel;
        uint16_t usID;
        uint16_t usPad;
    };
}

template <class T, int N>
class BSTSmallArray
{
public:
    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        T* pHeap;
        T Local[N];
    };
    uint32_t uiSize;

    T* GetData() { return (uiCapacity & 0x80000000) ? Local : pHeap; }
    T* begin() { return !uiSize ? 0 : GetData(); }
    T* end() { return !uiSize ? 0 : GetData() + uiSize; }
};


struct WaveData
{
    void* pVTable;
    uint32_t uiRefCount;
    uint32_t uiStateFlags;
    uint8_t pad10[0x10];
    tWAVEFORMATEX Format;
};

class BSGameSound
{
public:
    virtual ~BSGameSound();

    void SetVolume(float afVolume);
    bool QNoFilter() const { return ((uiSoundTypeFlags >> 15) & 1) != 0; }

    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    float vBeamEnd[3];
    float BackupPosition[3];
    uint32_t File[4];
    void* QueuedMessages[2];
    WaveData* pSource;
    const BSISoundCategory* pCategory;
    BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    uint16_t usStaticAttenuation;
    uint16_t usSystemAttenuation;
    uint16_t usDistanceAttenuation;
    uint16_t usFaderAttenuation;
    uint8_t ucFreqBase;
    uint8_t ucFreqVariance;
    uint8_t ucPriority;
    uint8_t ucMaxDistCoeff;
    uint8_t ucReverbIndex;
};


struct BSXAudio2StreamEvent;



#pragma pack(push, 1)
struct X3DAUDIO_DSP_SETTINGS
{
    float* pMatrixCoefficients;
    float* pDelayTimes;
    uint32_t SrcChannelCount;
    uint32_t DstChannelCount;
    float LPFDirectCoefficient;
    float LPFReverbCoefficient;
    float ReverbLevel;
    float DopplerFactor;
    float EmitterToListenerAngle;
    float EmitterToListenerDistance;
    float EmitterVelocityComponent;
    float ListenerVelocityComponent;
};
#pragma pack(pop)

class BSXAudio2GameSound : public BSGameSound, public IXAudio2VoiceCallback, public BSTEventSink<BSXAudio2StreamEvent>
{
private:
    virtual void OutputModelChangedImpl();

public:
    uint32_t Curve[3];
    X3DAUDIO_DISTANCE_CURVE_POINT pCurvePointsA[12];
    X3DAUDIO_DSP_SETTINGS DSPSettings;
    uint8_t Emitter[0x80];
    uint8_t Cone[0x24];
    IXAudio2SourceVoice* pSourceVoice;
    BSXAudio2StreamState* spStreamState;
};

// src: PC_PDB_2019 0x141afd0b0
void BSXAudio2GameSound::OutputModelChangedImpl()
{
    if (!pSourceVoice)
        return;

    if (pOutputModel && pOutputModel->QUsesSpatialization())
    {
        MemoryManager::AutoScrapBuffer buffer(DSPSettings.DstChannelCount * sizeof(float), 8);
        float* pLevels = (float*)buffer.pPtr;
        for (uint32_t i = 0; i < DSPSettings.SrcChannelCount; ++i)
        {
            BSSpeakerPosition position;
            pOutputModel->GetSpeakerPosition(DSPSettings.SrcChannelCount, i, position);
            MixToSpeakerConfig(position, BSXAudio2GameSound_pAudioImplementation->QChannelMask(), pLevels);
            for (uint32_t j = 0; j < DSPSettings.DstChannelCount; ++j)
                DSPSettings.pMatrixCoefficients[DSPSettings.SrcChannelCount * j + i] = pLevels[j];
        }
        pSourceVoice->SetOutputMatrix(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.pMatrixCoefficients, 0);
    }
    else
    {
        pSourceVoice->SetOutputMatrix(BSXAudio2GameSound_pAudioImplementation->QMasteringVoice(QNoFilter()), DSPSettings.SrcChannelCount,
            DSPSettings.DstChannelCount, DSPSettings.SrcChannelCount == 2 ? pDefaultStereoOutputMatrix : pDefaultMonoOutputMatrix, 0);
    }

    if (pOutputModel)
    {
        float levelA = pOutputModel->QReverbLevel();
        BSXAudio2GameSound_pAudioImplementation->SetReverbSendOnVoice(pSourceVoice, pSource->Format.nChannels, levelA, ucReverbIndex, QNoFilter());
        for (BSAudioMonitor::Request* it = MonitorsA.begin(), *e = MonitorsA.end(); it != e; ++it)
        {
            uint32_t uiID = it->usID;
            BSXAudio2GameSound_pAudioImplementation->SetMonitorSendOnVoice(pSourceVoice, DSPSettings.SrcChannelCount, uiID,
                pOutputModel->QHasMonitor(uiID) ? it->fLevel : 0.0f, QNoFilter());
        }
    }

    SetVolume(fCurrentVolume);
}
}   // namespace ns_BSXAudio2GameSound_OutputModelChangedImpl

// @f4 0x141afd390  bsaudio/xaudio2/BSXAudio2GameSound.cpp:973
namespace ns_BSXAudio2GameSound_RecalcAttenuationCurveImpl {



template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        T* item;
        Page* page;

        Iterator(T* item, Page* page) : item(item), page(page) {}

        void operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page) {
                    item = page->items;
                }
            }
        }

        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }
        const T& operator*() const { return *item; }
    };

    BSTObjectArena() : head(nullptr), insertLink(&head), tail(nullptr), spare(nullptr),
                       writeCursor(nullptr), readCursor(nullptr), count(0)
    {}
    ~BSTObjectArena();

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next) {
            item = tail->next->items;
        }
        return Iterator(item, nullptr);
    }

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head ? readCursor : nullptr, head);
    }

    uint32_t size() const { return count; }

private:
    Page* head;
    Page** insertLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

class BSISoundOutputModel {
public:
    struct BSAttenuationCurvePoint {
        float distance;
        float gain;
    };

    typedef BSTObjectArena<BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32> AttenuationCurve;

    struct BSIAttenuationCharacteristics {
        virtual ~BSIAttenuationCharacteristics();
        virtual float GetMaxDistance() const = 0;
        virtual void GetAttenuationCurve(AttenuationCurve& curve) const = 0;
    };

    virtual ~BSISoundOutputModel();
    virtual bool DoGetAttenuatesWithDistance() const = 0;
    virtual bool DoGetAttenuatesInMenu() const = 0;
    virtual bool DoGetUsesSubmix() const = 0;
    virtual bool HasAttenuation() const = 0;
    virtual bool DoGetUsesReverb() const = 0;
    virtual bool DoGetUsesSpeakerBias() const = 0;
    virtual bool DoGetAudibility(float distance) const = 0;
    virtual bool DoGetUsesHRTF() const = 0;
    virtual const BSIAttenuationCharacteristics* GetAttenuationCharacteristics() const = 0;
};

class BSGameSound {
public:
    virtual void OutputModelChangedImpl();
    virtual ~BSGameSound();
    virtual void UpdateSourceData();
    virtual bool IsReady() const;
    virtual void Unload();
    virtual void Init();
    virtual bool StartAsyncOpen();
    virtual bool IsLoading() const;
    virtual bool FinishAsyncOpen();
    virtual bool HandleExternalOpen();
    virtual bool Prepare();
    virtual void Copy(BSGameSound* sound, bool copyPlayback);
    virtual void UpdateEmitterPosition();

protected:
    unsigned char soundData[0x70];
    const BSISoundOutputModel* outputModel;
    unsigned char channelData[0x58];
    BSISoundOutputModel::BSAttenuationCurvePoint* attenuationCurve;
    uint32_t attenuationPointCount;
};

class BSXAudio2GameSound : public BSGameSound {
private:
    virtual void RecalcAttenuationCurveImpl();
    unsigned char emitterData[0x10c];
    float maxAttenuationDistance;
};

// src: PC_PDB_2019 0x141afd390
void BSXAudio2GameSound::RecalcAttenuationCurveImpl()
{
    if (outputModel && outputModel->HasAttenuation()) {
        const BSISoundOutputModel::BSIAttenuationCharacteristics* attenuation =
            outputModel->GetAttenuationCharacteristics();
        BSISoundOutputModel::AttenuationCurve attenCurve;
        attenuation->GetAttenuationCurve(attenCurve);
        const float maxDistance = attenuation->GetMaxDistance();
        maxAttenuationDistance = maxDistance;
        attenuationPointCount = attenCurve.size();

        uint32_t index = 0;
        for (const auto& point : attenCurve) {
            float distance = point.distance * (1.0f / maxDistance);
            if (distance > 0.0f) {
                if (distance >= 1.0f) {
                    distance = 1.0f;
                }
            } else {
                distance = 0.0f;
            }
            attenuationCurve[index].distance = distance;
            attenuationCurve[index].gain = point.gain;
            ++index;
        }

        UpdateEmitterPosition();
    }
}
}   // namespace ns_BSXAudio2GameSound_RecalcAttenuationCurveImpl

// @f4 0x141afd550  bsaudio/xaudio2/BSXAudio2GameSound.cpp:1006
namespace ns_BSXAudio2GameSound_DoApplyEffectChain {
struct XAUDIO2_EFFECT_DESCRIPTOR {
  IUnknown *pEffect;
  int InitialState;
  unsigned OutputChannels;
};
struct XAUDIO2_EFFECT_CHAIN {
  unsigned EffectCount;
  unsigned char pEffectDescriptors[sizeof(XAUDIO2_EFFECT_DESCRIPTOR *)];
  XAUDIO2_EFFECT_CHAIN(unsigned count, XAUDIO2_EFFECT_DESCRIPTOR *effects)
      : EffectCount(count) {
    memcpy(pEffectDescriptors, &effects, sizeof(effects));
  }
};
static_assert(sizeof(XAUDIO2_EFFECT_CHAIN) == 12, "XAudio2 chain layout");
struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails(void *) = 0;
  virtual long SetOutputVoices(const void *) = 0;
  virtual long __stdcall SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
};

struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(const Iterator &other) : entry(other.entry), block(other.block) {}
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct EffectQueue : ChunkQueue<IUnknown *> {
  void BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_dtor();
  ~EffectQueue() { BSTObjectArena_BSCXAPOWrapper_BSTObjectArenaScrapAlloc_32_dtor(); }
};
struct BSIAudioEffect;
struct EffectCollector {
  EffectQueue &queue;
};
struct EffectVisitor {
  struct Methods {
    bool (*visit)(EffectVisitor *, const BSIAudioEffect &);
  };
  const Methods *methods;
  const EffectCollector *const &collector;
};
extern const EffectVisitor::Methods BSIAudioEffectVisitor_std_reference_wrapper_lambda_f37815d3_vftable;
struct BSIAudioEffectChain {
  virtual void destroy() = 0;
  virtual void queryType() = 0;
  virtual void countEffects() = 0;
  virtual void visitEffects(EffectVisitor &) const = 0;
};
struct ScrapBuffer {
  XAUDIO2_EFFECT_DESCRIPTOR *data;
  void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t, unsigned);
  void MemoryManager_AutoScrapBuffer_dtor();
  ScrapBuffer(size_t bytes, unsigned align) { MemoryManager_AutoScrapBuffer_ctor_uint64(bytes, align); }
  ~ScrapBuffer() { MemoryManager_AutoScrapBuffer_dtor(); }
};
struct BSAudioDataSrcBase {
  char metadata[0x22];
  unsigned short channels;
};
struct BSGameSound {
  virtual void DoApplyEffectChain() = 0;
  char soundData[0x60];
  BSAudioDataSrcBase *spSource;
  void *pCategory, *pOutputModel;
  const BSIAudioEffectChain *pEffectChain;
};
class BSXAudio2GameSound : public BSGameSound {
  char mixerState[0x220 - sizeof(BSGameSound)];
  IXAudio2SourceVoice *pSourceVoice;
  virtual void DoApplyEffectChain();
};
// src: PC_PDB_2019 0x141afd550
void BSXAudio2GameSound::DoApplyEffectChain() {
  if (!pSourceVoice)
    return;
  if (!pEffectChain) {
    pSourceVoice->SetEffectChain(0);
  } else {
    EffectQueue effectA;
    {
      EffectCollector collect = {effectA};
      const EffectCollector *reference = &collect;
      EffectVisitor visitor = {&BSIAudioEffectVisitor_std_reference_wrapper_lambda_f37815d3_vftable, reference};
      pEffectChain->visitEffects(visitor);
    }
    if (effectA.count) {
      unsigned channels = spSource->channels;
      ScrapBuffer buf(effectA.count * sizeof(XAUDIO2_EFFECT_DESCRIPTOR), 8);
      XAUDIO2_EFFECT_DESCRIPTOR *effects = buf.data;
      unsigned count = 0;
      for (IUnknown *effect : effectA) {
        effects[count].pEffect = effect;
        effects[count].InitialState = true;
        effects[count].OutputChannels = channels;
        ++count;
      }
      XAUDIO2_EFFECT_CHAIN xa2EffectChain(count, effects);
      pSourceVoice->SetEffectChain(&xa2EffectChain);
      for (IUnknown *effect : effectA)
        effect->Release();
    }
  }
}
}   // namespace ns_BSXAudio2GameSound_DoApplyEffectChain
