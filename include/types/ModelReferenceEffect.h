// ModelReferenceEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/ReferenceEffect.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSAnimationGraphEvent;
class NiAVObject;
class NiRTTI;

class ModelReferenceEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ModelReferenceEffect();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool Init();
    virtual bool Update(float);
    virtual void UpdatePosition();
    virtual void UpdateParentCell(NiAVObject *);
    virtual NiAVObject *GetAttachRoot();
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    bool IsFlagSet(int) const;
    void SetFlag(int, bool);
    virtual void DetachImpl();
    bool AttachHitEffectArt();
    void SwitchFirstThirdPerson();
    bool CheckArtReady();
    void FinishArtReady();

    __declspec(align(8)) uint8_t HitEffectArtData[0x48];   // RefAttachTechniqueInput, 0x68
    BGSLoadGameSubBuffer LoadedDataSubBuffer;   // 0xb0
    BGSArtObject *pArtObject;   // 0xb8
    NiPointer<BGSArtObjectCloneTask> spCloneTask;   // 0xc0
    NiPointer<NiAVObject> spArtObject3D;   // 0xc8
    unsigned int uiFlags;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DetachHitEffectArt();
    void RestoreLoadedAnimationData();
};   // 0xd8
