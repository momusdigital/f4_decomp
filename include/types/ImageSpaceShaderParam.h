// ImageSpaceShaderParam: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "shared/NiTObjectArray.h"
#include "types/ImageSpaceEffectParam.h"

class NiTexture;

class ImageSpaceShaderParam : public ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceShaderParam();
    void ResizeConstantGroup(int, int);
    void SetVertexConstant(int, float, float, float, float);
    void SetVertexConstant(int, float *);
    void SetPixelConstant(int, float *, int);
    void SetPixelConstant(int, float, float, float, float);
    void SetPixelConstant(int, float *);
    void SetBlurClearMode();

    int iFiltermode;   // 0x8
    bool bClear;   // 0xc
    NiColorA fClearColor;   // 0x10
    bool bStencil;   // 0x20
    int eDepthStencilStencilMode;   // 0x24
    unsigned int uiStencilTestRef;   // 0x28
    float fDOFBlurRadius;   // 0x2c
    float *pfVertexConstantGroup;   // 0x30
    int iVSize;   // 0x38
    float *pfPixelConstantGroup;   // 0x40
    int iPSize;   // 0x48
    NiTObjectArray<NiPointer<NiTexture> > pInputTextures;   // 0x50
    __declspec(align(8)) uint8_t pInputFilterModes[0x18];   // NiTPrimitiveArray<enum BSGraphics::TextureFilterMode>, 0x68
    unsigned int uiDispatchX;   // 0x80
    unsigned int uiDispatchY;   // 0x84
    unsigned int uiSlice;   // 0x88

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearConstantGroup();
    void SetDispatchValues(unsigned int, unsigned int);
};   // 0x90
