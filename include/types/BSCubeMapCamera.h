// BSCubeMapCamera: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/NiCamera.h"

class BSShaderAccumulator;
class NiAVObject;
class NiCamera;

class BSCubeMapCamera : public NiCamera
{
public:
    virtual ~BSCubeMapCamera();
    virtual void Click(int, bool, bool, bool);
    void SetupTransformation(int);
    void AddCubeMapScene(NiAVObject *);
    void ClickCubeMap(int, bool, bool, bool);

    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> spCubeMapSceneA;   // 0x1a0
    NiPointer<BSShaderAccumulator> spAccumulator;   // 0x1b8
    NiPointer<BSShaderAccumulator> spAccumulatorBackground;   // 0x1c0
    NiPointer<NiCamera> spCameraBackground;   // 0x1c8
    NiColorA kSilhouetteColor;   // 0x1d0
};   // 0x1e0
