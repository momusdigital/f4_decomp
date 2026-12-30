// TESWaterReflections: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/CubeMapSide.h"
#include "types/NiPlane.h"

class BSCubeMapCamera;
class BSCullingProcess;
class BSShaderAccumulator;

class TESWaterReflections : public NiRefObject
{
public:
    virtual ~TESWaterReflections();
    bool Update();
    bool GetFlag(int);

    unsigned short usFlags;   // 0x10
    NiPlane ReflectWaterPlane;   // 0x14
    NiPointer<BSCubeMapCamera> spCubeMapCamera;   // 0x28
    NiPointer<BSShaderAccumulator> spSorter;   // 0x30
    BSCullingProcess *pCullingProcess;   // 0x38
    __declspec(align(8)) uint8_t spWaterMaterial[0x8];   // BSTSmartPointer<BSWaterShaderMaterial,BSTSmartPointerIntrusiveRefCount>, 0x40
    float fReflectionUpdateTimer;   // 0x48
    unsigned int uiCurrentCubeMapFace;   // 0x4c
    CubeMapSide SortedCubeMapSideA[6];   // 0x50
    bool bActiveThisFrame;   // 0x80
};   // 0x88
