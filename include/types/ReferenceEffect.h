// ReferenceEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/BSTempEffect.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiAVObject;
class NiPoint3;
class NiRTTI;
class ReferenceEffectController;
class TESObjectREFR;

class ReferenceEffect : public BSTempEffect
{
public:
    virtual ~ReferenceEffect();
    virtual bool Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject *);
    virtual void UpdatePosition();
    virtual NiAVObject *GetAttachRoot();
    virtual bool GetAttached() const;
    virtual void DetachImpl();
    virtual const NiRTTI *GetRTTI() const;
    static void InstantiateHitEffects(ReferenceEffectController &, BSSimpleList<ReferenceEffect *> *);
    static void InitializeTransientHitEffect(ReferenceEffect *, float, bool);
    static bool InitializeBipedAnimHitEffect(ReferenceEffect *);
    virtual bool Update(float);
    virtual void Detach();
    virtual bool GetManagerHandlesSaveLoad() const;
    Actor *GetTargetActor();
    bool CheckAge() const;
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual int GetType() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    static void GetAimVectorEndpoint(TESObjectREFR *, NiPoint3 &);
    virtual void HandleDeferredDeleteImpl();

    ReferenceEffectController *pController;   // 0x30
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x38
    __declspec(align(4)) uint8_t hAimAtTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x3c
    bool bFinished;   // 0x40
    bool bOwnController;   // 0x41

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearController();
    void SetOwnController(bool);
    bool QOwnController() const;
};   // 0x48
