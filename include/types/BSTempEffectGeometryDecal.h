// BSTempEffectGeometryDecal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometry;
class BSTriShape;
class NiNode;
class NiRTTI;
struct SkinnedDecalCSData;

class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    virtual ~BSTempEffectGeometryDecal();
    virtual bool SkinningCS();
    virtual const NiRTTI *GetRTTI() const;
    void DecalProjection();
    void FillConstantBuffer(const SkinnedDecalCSData &, const unsigned int &, unsigned char *);
    virtual int GetType() const;
    virtual void Attach();
    void DetachFromWorld();
    virtual void SaveGame(BGSSaveGameBuffer *);
    virtual void LoadGame(BGSLoadGameBuffer *);

    SkinnedDecalCSData *pCSData;   // 0x30
    __declspec(align(8)) uint8_t hBaseTexture[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x38
    NiPointer<BSGeometry> spDecalGeometry;   // 0x40
    NiPointer<BSTriShape> spGeometry;   // 0x48
    unsigned short *pOldIndex;   // 0x50
    NiPointer<NiNode> spParent;   // 0x58
    NiPointer<NiNode> spDecalParent;   // 0x60
    NiMatrix3 kProjection;   // 0x70
    NiPoint3 pOrigin;   // 0xa0
    NiPoint3 pVector;   // 0xac
    float fScale;   // 0xb8
    int iNumVerts;   // 0xbc
    unsigned int iBodyParts;   // 0xc0
    float fDecalRotation;   // 0xc4
    unsigned char SubTex;   // 0xc8
    bool bDecalLoaded;   // 0xc9
    bool bFading;   // 0xca
};   // 0xd0
