// BSSoundHandle.h: BSSoundHandle, the handle a caller keeps on a sound it started (header of 23 Dec 2026; standards Q5: use it,
// do not redefine it).
// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes), with the field names the matched copy of BSFaceGenAnimationData::UpdateMorphsFromLip
// (0x140667e50, src: PC_PDB_2019) carries: iSoundID, bAssumeSuccess, eState. Bytes 0x6..0x8 are padding.
// Members: the ones the tree binds at a 1.10.163 address. The constructor is opt-in, as in BSFixedString.h: #define
// BSSOUNDHANDLE_SPECIAL_MEMBERS before the first #include. It is the game's inlined form, as BSFaceGenAnimationData's
// constructor (0x140668430) writes it: no sound (0xffffffff), then both bytes zero.
#pragma once
#include "f4_common.h"

class BSISoundCategory;
class BSISoundOutputModel;
class NiAVObject;
class NiPoint3;
class BSIAudioEffectChain;
class BSSoundHandle {
public:
#if defined(BSSOUNDHANDLE_SPECIAL_MEMBERS)
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
#endif
    bool IsPlaying() const;   // 0x141ac8150

    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;   // 0x4
    unsigned char eState;   // 0x5

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    bool Play();
    bool Pause();
    bool Stop();
    bool IsPaused() const;
    bool IsValid() const;
    unsigned int GetSoundType() const;
    void SetSoundCategory(const BSISoundCategory *, unsigned short);
    void SetOutputModel(const BSISoundOutputModel *);
    bool SetVolume(float);
    bool FadeVolume(float, unsigned short, unsigned short, unsigned short);
    bool SetStaticAttenuation(unsigned short);
    unsigned __int64 GetDuration() const;
    bool IsReady() const;
    bool SetPosition(const NiPoint3 &);
    bool SetBeamEnd(const NiPoint3 &);
    void SetObjectToFollow(NiAVObject *);
    void Seek(unsigned __int64);
    unsigned int GetPlaybackPosition() const;
    void SetCompletionCallback(void *, void *);
    bool Release(bool);
    bool NonForwardingRelease(bool);
    bool FadeInPlay(unsigned short);
    bool FadeOutAndRelease(unsigned short);
    void SetPriority(unsigned char);
    void CloneState(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool PlayAfter(unsigned __int64);
    int GetLoopType() const;
    bool IsEnvelopeLoop() const;
    void SetEffectChain(const BSIAudioEffectChain *);
    void SetReverbIndex(unsigned char);
    float GetVolume() const;
    bool SetFrequency(float);
    bool SetFrequencyVariance(unsigned char);
    void ClearFollowedObject();
    void SetFollowsListener(bool);
    bool FadeTo(unsigned short, unsigned short);
};
