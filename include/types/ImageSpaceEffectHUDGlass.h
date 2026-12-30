// ImageSpaceEffectHUDGlass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSDynamicTriShape;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class ImageSpaceShaderParam;

class ImageSpaceEffectHUDGlass : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectHUDGlass();
    ImageSpaceShaderParam *SetupHelper(ImageSpaceManager *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);

    bool bClearMode;   // 0xb0
    unsigned int uiCurrentGeoemtry;   // 0xb4
    BSDynamicTriShape *pGeometry[5];   // 0xb8
    BSDynamicTriShape *pClearGeometry[5];   // 0xe0
    void *pUIShaderFXInfoArray;   // const BSTArray<UIShaderFXInfo,BSTAlignedHeapArrayAllocator<16>::Allocator> *, 0x108
    bool UsedQuads;   // 0x110

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    bool UpdateGeometry(BSDynamicTriShape *);
    void SetUIFXInfoArrays(void *);
};   // 0x118
