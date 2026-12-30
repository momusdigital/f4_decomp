// BSDistantObjectInstanceRenderer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"

class BSDistantObjectInstanceDataBlock;
class BSLightingShaderMaterial;
class BSRenderPass;
class BSTriShape;
class NiTexture;

class BSDistantObjectInstanceRenderer
{
public:
    // src: PC_PDB_2019
    enum BlockState : unsigned int
    {
        NORMAL,
        SHOWING_ALL,
        CULLED,
    };

    void SetTextures(NiTexture *, NiTexture *, NiTexture *);
    unsigned int AddBlock(BSTriShape *, BSDistantObjectInstanceDataBlock *);
    void RemoveBlock(unsigned int);
    void UpdateBlockVisibility(unsigned int, void *);
    void ShowAllForBlock(const unsigned int);
    void UnCullBlock(const unsigned int);
    void CullBlock(const unsigned int);
    void Render();
    static BSDistantObjectInstanceRenderer &QInstance();
    void *CreateVisibilityBuffer(BSDistantObjectInstanceDataBlock *);

    __declspec(align(8)) uint8_t ObjectTypes[0x18];   // BSTArray<BSDistantObjectInstanceRenderer::InstancedGeom,BSTArrayHeapAllocator>, 0x0
    unsigned int uiNextHandle;   // 0x18
    BSRenderPass *pPass;   // 0x20
    BSLightingShaderMaterial *pMaterial;   // 0x28
    unsigned int uiGeomCount;   // 0x30
    NiPoint3 WorldOffset;   // 0x34
    NiMatrix3 WorldRotate;   // 0x40
    bool bEnabled;   // 0x70
};   // 0x80
