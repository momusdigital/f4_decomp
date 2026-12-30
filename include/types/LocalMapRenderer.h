// LocalMapRenderer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSCullingProcess.h"
#include "types/ImageSpaceShaderParam.h"
#include "types/LocalMapCamera.h"

class BSShaderAccumulator;
class NiNode;
class NiTexture;

class LocalMapRenderer
{
public:
    NiTexture *Render(bool);
    void SetupFogOfWar();

    BSCullingProcess Culler;   // 0x0
    LocalMapCamera Camera;   // 0x1a0
    NiPointer<BSShaderAccumulator> spAccumulator;   // 0x208
    ImageSpaceShaderParam ImageSpaceParam;   // 0x210
    int iRenderTarget;   // 0x2a0
    int iRenderMode;   // 0x2a4
    NiPointer<NiNode> spFogOfWarOverlay;   // 0x2a8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool QFogOfWarEnabled();
};   // 0x2b0
