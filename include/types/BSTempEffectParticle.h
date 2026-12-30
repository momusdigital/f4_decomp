// BSTempEffectParticle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiAVObject.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "types/BSTempEffect.h"

class BGSDecalEmitter;
class BGSImpactData;
class BGSParticleObjectCloneTask;
class NiAVObject;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiRTTI;
class TESObjectCELL;

class BSTempEffectParticle : public BSTempEffect
{
public:
    virtual ~BSTempEffectParticle();
    virtual const NiRTTI *GetRTTI() const;
    static BSTempEffectParticle *Spawn(TESObjectCELL *, float, const char *, const NiMatrix3 &, const NiPoint3 &, float, unsigned int, NiAVObject *);
    static BSTempEffectParticle *Spawn(TESObjectCELL *, float, const char *, const NiPoint3 &, const NiPoint3 &, float, unsigned int, NiAVObject *);
    void PlaySequence(const char *);
    float GetControllerLifetime(NiAVObject *);
    void SetDecalImpactData(BGSImpactData *);
    virtual int GetType() const;
    virtual bool Update(float);
    bool CheckAttachParticleObject();
    void Init();
    static void ResetGravity(NiAVObject *);

    NiPointer<NiAVObject> spParticleObject;   // 0x30
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;   // 0x38
    __declspec(align(8)) uint8_t ModelHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x40
    NiPointer<NiNode> spParentNode;   // 0x48
    NiMatrix3 Rotation;   // 0x50
    NiPoint3 Position;   // 0x80
    float fScale;   // 0x8c
    unsigned int uiFlags;   // 0x90
    NiPointer<NiAVObject> spFollowObject;   // 0x98
    NiTransform kFollowOffset;   // 0xa0
    BGSImpactData *pDecalImpactData;   // 0xe0
    BGSDecalEmitter *pDecalEmitter;   // 0xe8
    BSSoundHandle Sound1;   // 0xf0
    BSSoundHandle Sound2;   // 0xf8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiAVObject *GetParticleObject();
    NiAVObject *GetFollowObject();
    void StartSounds();
    void StopSounds();
};   // 0x100
