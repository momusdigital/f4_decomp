// ShaderReferenceEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSMagicShaderParticles.h"
#include "types/ReferenceEffect.h"

class BGSSaveGameBuffer;
class BSEffectShaderData;
class BSTempEffect;
class NiAVObject;
class NiRTTI;
class NiTexture;
class TESBoundObject;
class TESEffectShader;

struct BSPackedTask;
class TESTexture;
class ShaderReferenceEffect : public ReferenceEffect
{
public:
    virtual ~ShaderReferenceEffect();
    virtual const NiRTTI *GetRTTI() const;
    virtual bool Init();
    virtual bool Update(float);
    virtual void UpdatePosition();
    virtual void ClearTarget();
    virtual NiAVObject *GetAttachRoot();
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void Push();
    virtual bool GetStackableMatch(BSTempEffect *) const;
    virtual void DetachImpl();
    void ClearTextureRequests();
    void RequestTextures();
    bool CheckTextures();
    void StartParticleShaders();

    BSMagicShaderParticles Particles;   // 0x48
    __declspec(align(8)) uint8_t TextureRequestA[0x18];   // BSTArray<BSTTuple<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResourc, 0x68
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> AddOnObjects;   // 0x80
    __declspec(align(8)) uint8_t ModelHandlesA[0x18];   // BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTr, 0x98
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> TargetArray;   // 0xb0
    BSSoundHandle hSoundHandle;   // 0xc8
    NiPointer<NiTexture> spTextureShaderTexture;   // 0xd0
    NiPointer<NiTexture> spTextureBlockOutTexture;   // 0xd8
    NiPointer<NiTexture> spTexturePaletteTexture;   // 0xe0
    TESBoundObject *pWornObject;   // 0xe8
    TESEffectShader *pEffectData;   // 0xf0
    BSEffectShaderData *pEffectShaderData;   // 0xf8
    NiPointer<NiAVObject> spLastRootNode;   // 0x100
    float fAlphaTimer;   // 0x108
    float fAddonAlpha;   // 0x10c
    float fAddonScale;   // 0x110
    float fEffectShaderAge;   // 0x114
    unsigned int uiFlags;   // 0x118
    unsigned int uiPushCount;   // 0x11c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void QueuedClear(const BSPackedTask &);
    bool IsFlagSet(int) const;
    void RequestTexture(TESTexture *, NiPointer<NiTexture> *, bool);
};   // 0x120
