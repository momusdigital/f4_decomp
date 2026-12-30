// BSCombinedTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSTriShape.h"

class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiTransform;

class NiTexture;
class BSCombinedTriShape : public BSTriShape
{
public:
    // src: PC_PDB_2019
    enum TexTypes : unsigned int
    {
        DIFFUSE,
        NORMAL,
        SPECULAR,
        GLOW,
        LOOKUP,
        TT_COUNT,
    };

    virtual ~BSCombinedTriShape();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSCombinedTriShape *, NiCloningProcess &);
    void SetTextureFileName(unsigned int, unsigned int, const BSFixedString &);
    void CheckModelBounds();
    void SetSubGeomLocalTransform(const NiTransform &, unsigned int);
    void UpdateCPUWorldBuffer();
    void SetupCombinedData();
    virtual void UpdateWorldBound();

    __declspec(align(8)) uint8_t pTextureFileNames[0x28];   // BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>, 0x170
    __declspec(align(8)) uint8_t pStaticTextures[0x28];   // NiPointer<BSTextureArray::StaticTexture>[40], 0x198
    __declspec(align(8)) uint8_t WorldDatas[0x18];   // BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>, 0x1c0
    void *pCombinedData;   // BSCombinedTriShape::CombinedData *, 0x1d8
    void *pDynamicData;   // BSGraphics::StructuredBuffer *, 0x1e0
    void *pMaterialData;   // BSGraphics::StructuredBuffer *, 0x1e8
    void *pLocalMaterialData;   // BSCombinedTriShapeUtil::CombineObjectsMaterialHandle *, 0x1f0
    unsigned int uiNumObjects;   // 0x1f8
    unsigned int uiMaterialSize;   // 0x1fc
    __declspec(align(8)) uint8_t EnvMapArray[0x18];   // BSTArray<BSGraphics::Texture *,BSTArrayHeapAllocator>, 0x200

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    const NiTexture *GetNiTexture(unsigned int) const;
    NiTexture *GetNiTexture(unsigned int);
};   // 0x220
