// WeaponEnchantmentController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ReferenceEffectController.h"

class Actor;
class ActorMagicCaster;
class BGSArtObject;
class NiAVObject;
class TESEffectShader;
class TESObjectWEAP;

class WeaponEnchantmentController : public ReferenceEffectController
{
public:
    virtual ~WeaponEnchantmentController();
    virtual NiAVObject *GetAttachRoot() const;
    virtual float GetParticleAttachExtent();
    void SetAttachRoot();

    ActorMagicCaster *pCaster;   // 0x8
    Actor *pTarget;   // 0x10
    TESEffectShader *pShader;   // 0x18
    BGSArtObject *pArt;   // 0x20
    NiAVObject *pAttachRoot;   // 0x28
    TESObjectWEAP *pLastWeapon;   // 0x30
    bool bFirstPerson;   // 0x38
};   // 0x40
