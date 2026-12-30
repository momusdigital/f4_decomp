// UI3DSceneManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/ImageSpaceModifierInstance.h"
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/NiFrustum.h"

class BSCullingProcess;
class BSShaderAccumulator;
class ImageSpaceModifierInstance;
class MenuLight;
class NiAVObject;
class NiCamera;
class NiMatrix3;
class NiNode;
class NiPoint3;
class ShadowSceneNode;

class NiPoint2;
class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void CreateUICamera();
    void AttachChild(NiAVObject *, int);
    void AttachChild(NiAVObject *);
    void PushLightScheme(int);
    void PopLightScheme(int);
    void SetCameraLookAt(const NiPoint3 &);
    void SetCameraRotate(const NiMatrix3 &);
    void SetCameraFOV(float);
    void SetCameraFrustumForPipboy();
    void SetVatsEffectCamera(bool);
    void InitLightingSchemes();

    BSCullingProcess *p3dInterfaceCullingProcess;   // 0x8
    NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;   // 0x10
    NiPointer<NiCamera> spUICamera;   // 0x18
    BSSpinLock ScenegraphLock;   // 0x20
    ShadowSceneNode *pShadowNode;   // 0x28
    NiNode *pSchemeParentNodesA[8];   // 0x30
    BSTArray<MenuLight *,BSTArrayHeapAllocator> LightingSchemes;   // 0x70
    int eLightScheme;   // 0x88
    __declspec(align(8)) uint8_t LightSchemeStackA[0x18];   // BSTArray<enum INTERFACE_LIGHT_SCHEME,BSTArrayHeapAllocator>, 0x90
    BSTArray<NiPointer<ImageSpaceModifierInstance>,BSTArrayHeapAllocator> ImageSpaceMods;   // 0xa8
    NiPoint3 kLastCameraTranslate;   // 0xc0
    NiMatrix3 kLastCameraRotate;   // 0xd0
    NiFrustum kLastCameraFrustum;   // 0x100

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DetachChild(NiAVObject *, int);
    void DetachChild(NiAVObject *);
    void RestoreCamera();
    void SetCameraPosition(const NiPoint3 &);
    void GetRayFromScreenPoint(NiPoint3 &, NiPoint3 &, NiPoint2 &);
    void GetScreenPointFromWorldPoint(NiPoint3 &, NiPoint3 &);
    void AddImageSpaceMod(NiPointer<ImageSpaceModifierInstance> &);
    void RefreshSchemeLights(int);
};   // 0x120
