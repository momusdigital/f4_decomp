// Functions of bsaudio/BSGameSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/BSAudioManager.h"
#include "types/BSGameSound.h"
#include "types/BSAudioDataSrcBase.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSIAudioEffectChain.h"

// @f4 0x141aeecc0  bsaudio/BSGameSound.cpp:330
namespace ns_BSGameSound_CalcEffectiveDistance {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }

    float x, y, z;
};


BSAudioManager* BSAudioManager_QInstance();                          // BSAudioManager::QPlatformInstance
const NiPoint3* BSAudioManager_GetListenerPosition(BSAudioManager* apManager);   // BSAudioManager::GetListenerFront (listener position)
const NiPoint3* BSAudioManager_GetListenerFront(BSAudioManager* apManager);   // BSAudioManager::GetListenerFront (second listener vector)

class BSSoundMessage;
class BSISoundOutputModel;
class BSGameSound
{
public:
    virtual ~BSGameSound();

protected:
    float CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const;

    uint64_t uiUnknown08;        // MonitorsA (BSTSmallArray), not used here
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    NiPoint3 vBeamEnd;           // +0x30
    NiPoint3 BackupPosition;     // +0x3C
    uint32_t uiFileDir;          // +0x48 File (BSResource::ID)
    uint32_t uiFileName;
    uint32_t uiFileExt;
    uint32_t uiFilePad;
    BSSoundMessage* pQueuedMessagesHead;   // +0x58 QueuedMessages
    BSSoundMessage* pQueuedMessagesTail;
    BSAudioDataSrcBase* spSource;              // +0x68
    const BSISoundCategory* pCategory;       // +0x70
    const BSISoundOutputModel* pOutputModel;    // +0x78
    const BSIAudioEffectChain* pEffectChain;    // +0x80
    uint64_t uiLastPositionSetTime;  // +0x88
    unsigned int uiSoundID;          // +0x90
    unsigned int uiSoundTypeFlags;   // +0x94
    unsigned int uiStateFlags;       // +0x98
};

// src: PC_PDB_2019 0x141aeecc0
float BSGameSound::CalcEffectiveDistance(const NiPoint3& arActualPosition, NiPoint3& arEffectivePosition) const
{
    const NiPoint3& listenerPos = *BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
    arEffectivePosition = arActualPosition;
    bool bBeam = ((uiStateFlags >> 6) & 1) != 0;
    if (bBeam)
    {
        NiPoint3 beamEnd = vBeamEnd;
        NiPoint3 toBeamEnd = beamEnd - arActualPosition;
        float fDot = (listenerPos - arActualPosition) * toBeamEnd;
        if (fDot > 0.0f)
        {
            float fLengthSq = toBeamEnd * toBeamEnd;
            if (fLengthSq <= fDot)
            {
                arEffectivePosition = beamEnd;
            }
            else
            {
                float fRatio = fDot / fLengthSq;
                arEffectivePosition = toBeamEnd * fRatio + arActualPosition;
            }
        }
    }
    else if ((uiSoundTypeFlags & 0x400) || ((uiSoundTypeFlags & 2) && !(uiSoundTypeFlags & 4)))
    {
        arEffectivePosition = listenerPos + *BSAudioManager_GetListenerFront(BSAudioManager_QInstance()) * 69.99f;
    }
    return (arEffectivePosition - listenerPos).Length();
}
}   // namespace ns_BSGameSound_CalcEffectiveDistance

// @f4 0x141aef040  bsaudio/BSGameSound.cpp:227
namespace ns_BSGameSound_Set2DAttenuation {
extern const float real_3727c5ac;

class BSGameSound
{
public:
    virtual void OutputModelChangedImpl(); virtual void v1(); virtual void IsSeeking(); virtual void GetCurrentPlaybackPosition(); virtual void PriorityTest(); virtual void SyncOpen();
    virtual void StartAsyncOpen(); virtual void TestAsyncOpenReady(); virtual void FinishAsyncOpen(); virtual void HandleExternalOpen(); virtual void Prepare(); virtual void Copy();
    virtual void UpdateEmitterPosition(); virtual void Update(); virtual void DoApplyFrequency(); virtual void Seek(); virtual void WaitForSyncedSeek(); virtual void SeekForClone();
    virtual void PlayImpl(); virtual void PauseImpl(); virtual void StopImpl(); virtual void StartSyncedPlaybackImpl(); virtual void StopSyncedPlaybackImpl();
    virtual void NotifyChanged();

    uint8_t pad08[0x9c];
    float fCurrentVolume;
    uint8_t padA8[0x10];
    uint16_t usDistanceAttenuation;

    uint16_t Calc2DAttenuation() const;
    void Set2DAttenuation();
};

// src: PC_PDB_2019 0x141aef040
void BSGameSound::Set2DAttenuation()
{
    usDistanceAttenuation = Calc2DAttenuation();
    float volume = fCurrentVolume;
    float limit = 1.0f;
    if (volume <= limit)
    {
        limit = real_3727c5ac;
        if (volume >= limit)
            limit = volume;
    }
    fCurrentVolume = limit;
    NotifyChanged();
}
}   // namespace ns_BSGameSound_Set2DAttenuation

// @f4 0x141aef530  bsaudio/BSGameSound.cpp:282
extern const float real_3f800000;
extern const float real_3727c5ac;


// src: PC_PDB_2019 0x141aef530
void BSGameSound::SetVolume(float afNewVolume)
{
    float volume = real_3f800000;
    if (afNewVolume <= volume)
    {
        volume = real_3727c5ac;
        if (afNewVolume >= volume)
            volume = afNewVolume;
    }
    *(float*)((uint8_t*)this + 0xa4) = volume;
    void** vtable = *(void***)this;
    ((void (__fastcall *)(BSGameSound*, float))vtable[0xb8 / 8])(this, afNewVolume);
}
