// BSRenderPass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSGeometry;
class BSInstanceGroupPass;
class BSLight;
class BSShader;
class BSShaderProperty;
class NiAlphaProperty;

class BSRenderPass
{
public:
    void Set(BSShader *, BSShaderProperty *, BSGeometry *, unsigned int, unsigned char, BSLight **);
    void SetLights(unsigned char, BSLight **);
    BSShaderProperty *GetShaderProperty() const;
    NiAlphaProperty *GetAlphaProperty() const;
    BSRenderPass *GetNext() const;
    void SetNext(BSRenderPass *);
    BSLight **QLights() const;
    unsigned char QNumLights() const;

    char *pCommandBuffer;   // 0x0
    BSShader *pShader;   // 0x8
    BSShaderProperty *pShaderProperty;   // 0x10
    BSGeometry *pGeometry;   // 0x18
    BSInstanceGroupPass *pInstanceGroupPass;   // 0x20
    __declspec(align(8)) uint8_t pDebrisInstanceGroupPass[0x8];   // NiPointer<NVFlex::DebrisInstanceGroupPass>, 0x28
    BSLight **ppSceneLights;   // 0x30
    BSRenderPass *pNext;   // 0x38
    BSRenderPass *pPassGroupNext;   // 0x40
    unsigned int uiPassEnum;   // 0x48
    unsigned char eAccumulationHint;   // 0x4c
    unsigned char ucExtraParam;   // 0x4d
    unsigned char ucLODMode;   // 0x4e
    bool bFirstPerson;   // 0x4f
    unsigned char ucNumLights;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
    static void EnableBatchAllocMode(bool);
};   // 0x58
