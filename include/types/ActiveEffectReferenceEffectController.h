// ActiveEffectReferenceEffectController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/ReferenceEffectController.h"

class ActiveEffect;
class BGSArtObject;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class TESEffectShader;

class TESObjectREFR;
class ActiveEffectReferenceEffectController : public ReferenceEffectController
{
public:
    virtual ~ActiveEffectReferenceEffectController();
    virtual bool GetUseSourcePosition() const;
    virtual bool GetNoInitialFlare() const;
    virtual BGSArtObject *GetHitEffectArt() const;
    virtual TESEffectShader *GetHitEffectShader() const;
    virtual bool EffectShouldFaceTarget() const;
    virtual bool GetAllowNo3D() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    ActiveEffect *pEffect;   // 0x8
    NiPoint3 WindPoint;   // 0x10
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTarget(TESObjectREFR *);
};   // 0x20
