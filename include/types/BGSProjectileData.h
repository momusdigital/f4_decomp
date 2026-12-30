// BGSProjectileData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSCollisionLayer;
class BGSExplosion;
class BGSProjectile;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class TESObjectLIGH;
class TESObjectWEAP;

struct BGSProjectileData
{
public:
    unsigned int iFlags;   // 0x0
    float fGravity;   // 0x4
    float fSpeed;   // 0x8
    float fRange;   // 0xc
    TESObjectLIGH *pLight;   // 0x10
    TESObjectLIGH *pMuzzleFlashLight;   // 0x18
    float fExplosionProximity;   // 0x20
    float fExplosionTimer;   // 0x24
    BGSExplosion *pExplosionType;   // 0x28
    BGSSoundDescriptorForm *pActiveSoundLoop;   // 0x30
    float fMuzzleFlashDuration;   // 0x38
    float fFadeOutTime;   // 0x3c
    float fForce;   // 0x40
    BGSSoundDescriptorForm *pCountdownSound;   // 0x48
    BGSSoundDescriptorForm *pDeactivateSound;   // 0x50
    TESObjectWEAP *pDefaultWeaponSource;   // 0x58
    float fConeSpread;   // 0x60
    float fCollisionRadius;   // 0x64
    float fLifetime;   // 0x68
    float fRelaunchInterval;   // 0x6c
    BGSTextureSet *pDecalData;   // 0x70
    BGSCollisionLayer *pCollisionLayer;   // 0x78
    BGSProjectile *pVATSProjectile;   // 0x80
    unsigned char ucTracerFrequency;   // 0x88
};   // 0x90
