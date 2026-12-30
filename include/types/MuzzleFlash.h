// MuzzleFlash: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BGSProjectile;
class NiLight;
class TESObjectREFR;
class TESObjectWEAP;

class Projectile;
class MuzzleFlash
{
public:
    void Init(TESObjectREFR *);
    void Update(float, TESObjectREFR *);
    void Position3D(TESObjectREFR *, bool);
    void Enable();

    bool bEnabled;   // 0x0
    bool bMPSEnabled;   // 0x1
    bool bUpdateLight;   // 0x2
    float fEnableTimer;   // 0x4
    float fDurationTimer;   // 0x8
    NiPointer<NiAVObject> spAVObject;   // 0x10
    NiPointer<NiAVObject> spFireNode;   // 0x18
    NiPointer<NiLight> spLight;   // 0x20
    BGSProjectile *pProjectile;   // 0x28
    TESObjectWEAP *pWeaponSource;   // 0x30
    __declspec(align(4)) uint8_t hParentReference[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AttachLight();
    void UpdateLight(bool);
    void DetachLight();
    static void SpawnMuzzleFlash(TESObjectREFR *, Projectile *);
};   // 0x40
