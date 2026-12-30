// OwnedController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/ReferenceEffectController.h"

class BGSArtObject;
class BGSSaveGameBuffer;
class TESEffectShader;
class TESObjectREFR;

class OwnedController : public ReferenceEffectController
{
public:
    virtual ~OwnedController();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    void UpdateAttachRootOverride();
    void SetTargetReference(TESObjectREFR *);

    TESEffectShader *pShader;   // 0x8
    BGSArtObject *pArt;   // 0x10
    NiPointer<NiAVObject> spAttachRootOverride;   // 0x18
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x20
    __declspec(align(4)) uint8_t hFacingTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x24
};   // 0x28
