// BSGameSound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "types/SoundMessageList.h"

class BSIAudioEffectChain;
class BSISoundCategory;
class BSISoundOutputModel;
class BSSoundMessage;
class NiPoint3;

class BSFixedString;
class BSGameSound
{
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
    virtual void SeekForClone(const BSGameSound &);
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl(bool);
    virtual void StartSyncedPlaybackImpl(BSGameSound &);
    virtual void StopSyncedPlaybackImpl(BSGameSound &);
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();
    virtual void DoApplyReverbIndex();
    virtual void SetEmitterPositionImpl(const NiPoint3 &);
    virtual void GetEmitterPositionImpl(NiPoint3 &) const;
    bool OpenResult(bool);
    short CalcEffectiveVolumeMillibels() const;
    float CalcEffectiveDistance(const NiPoint3 &, NiPoint3 &) const;
    static unsigned int CalcEnvFastSeekSample(unsigned int, unsigned int, unsigned int, unsigned int, const BSTArray<unsigned int,BSTArrayHeapAllocator> &, const char *);
    void Set2DAttenuation();
    void QueueMessage(BSSoundMessage *);
    bool HasQueuedMessages() const;
    bool IsPlaying() const;
    bool QPositionSet() const;
    bool IsPaused() const;
    bool IsInaudible() const;
    void SetFading(bool);
    void SetOwnsStream(bool);
    bool QOwnsStream() const;
    bool QExplicitPause() const;
    bool IsLoopingSound() const;
    bool IsMusic() const;
    bool QProtectedOutput() const;
    bool Is3DSound() const;
    bool Is2DRadiusSound() const;
    void SetStaticAttenuation(unsigned short);
    float GetLastDistanceToListener() const;
    void SetBeamEnd(const NiPoint3 &);
    bool PriorityTest(unsigned char) const;
    void Pause(bool);
    void UnPause(bool);
    void Stop(bool);
    void StartSyncedPlayback(BSGameSound &);
    void StopSyncedPlayback(BSGameSound &);
    void SetVolume(float);
    void SetEmitterPosition(const NiPoint3 &);
    void GetEmitterPosition(NiPoint3 &) const;
    float GetMaxDistance() const;
    void SetFrequency(float);
    void CalcInitialFrequency();
    bool IsInCategory(const BSISoundCategory *, bool) const;
    void SetOutputModel(const BSISoundOutputModel *);
    void SetEffectChain(const BSIAudioEffectChain *);
    unsigned short Calc2DAttenuation() const;
    void SetReverbIndex(unsigned char);

    __declspec(align(8)) uint8_t MonitorsA[0x28];   // BSTSmallArray<BSAudioMonitor::Request,3>, 0x8
    NiPoint3 vBeamEnd;   // 0x30
    NiPoint3 BackupPosition;   // 0x3c
    __declspec(align(8)) uint8_t File[0xc];   // BSResource::ID, 0x48
    SoundMessageList QueuedMessages;   // 0x58
    __declspec(align(8)) uint8_t spSource[0x8];   // BSTSmartPointer<BSAudioDataSrcBase,BSTSmartPointerIntrusiveRefCount>, 0x68
    const BSISoundCategory *pCategory;   // 0x70
    const BSISoundOutputModel *pOutputModel;   // 0x78
    const BSIAudioEffectChain *pEffectChain;   // 0x80
    unsigned __int64 uiLastPositionSetTime;   // 0x88
    unsigned int uiSoundID;   // 0x90
    unsigned int uiSoundTypeFlags;   // 0x94
    unsigned int uiStateFlags;   // 0x98
    unsigned int uiSourceID;   // 0x9c
    unsigned int uiAlternateID;   // 0xa0
    float fCurrentVolume;   // 0xa4
    float fDistanceToListener;   // 0xa8
    float fInitialFrequencyMult;   // 0xac
    float fCurrentFreqModifier;   // 0xb0
    unsigned short usStaticAttenuation;   // 0xb4
    unsigned short usSystemAttenuation;   // 0xb6
    unsigned short usDistanceAttenuation;   // 0xb8
    unsigned short usFaderAttenuation;   // 0xba
    unsigned char ucFreqBase;   // 0xbc
    unsigned char ucFreqVariance;   // 0xbd
    unsigned char ucPriority;   // 0xbe
    unsigned char ucMaxDistCoeff;   // 0xbf
    unsigned char ucReverbIndex;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float CalcEffectiveVolumeAmplitude() const;
    float UpdateFrequencyModifier();
    const BSFixedString &QDebugIdentifier() const;
    const char *QDebugIDCString() const;
    bool HasBeenOpened() const;
    bool IsPlayable() const;
    bool IsValid() const;
    bool IsInDecay() const;
    bool QFreqDirty() const;
    float GetVolume() const;
    bool IsSoundFinished() const;
    bool HasPlayed() const;
    unsigned int GetSize() const;
    bool IsEnvelopeLoop() const;
    bool IsEnvelopeLoopFast() const;
    bool IsOneShot() const;
    void MakeOneShot();
    unsigned int GetSoundType() const;
    unsigned short GetStaticAttenuation() const;
    unsigned __int64 QLastPositionSetTime() const;
    unsigned short GetSystemAttenuation() const;
    const NiPoint3 &GetBeamEnd() const;
    bool IsValidBeam() const;
    bool IsFinishedOneShot() const;
    void Play();
    const NiPoint3 &QBackupPosition() const;
    void RecalcAttenuationCurve();
    bool MatchesSoundHash(unsigned __int64) const;
    bool MatchesSoundHash(BSGameSound *) const;
    unsigned __int64 GetSoundHash() const;
};   // 0xc8
