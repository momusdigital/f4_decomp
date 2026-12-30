// BSShaderUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BSCullingProcess;
class BSGeometry;
class BSMultiBound;
class BSMultiBoundShape;
class BSSceneGraph;
class BSShaderAccumulator;
class BSTriShape;
class NiAVObject;
class NiCamera;
class NiColorA;
class NiCullingProcess;
class NiFrustumPlanes;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class ShadowSceneNode;

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject *, float, bool);
    static void InitSDM();
    static void SetShadowFlags(NiAVObject *);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 &, NiCullingProcess &, BSMultiBoundShape *);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 &, NiCullingProcess &, BSMultiBound *);
    static NiColorA GetMultiBoundDebugColor(NiCullingProcess &, BSMultiBound *);
    static void AccumulateScene(NiCamera *, NiAVObject *, BSCullingProcess &, bool);
    static void AccumulateSceneArray(NiCamera *, const BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> &, BSCullingProcess &, bool);
    static void RenderScene(NiCamera *, BSShaderAccumulator *, bool);
    static void RenderSceneDeferred(NiCamera *, BSShaderAccumulator *, NiCullingProcess &, ShadowSceneNode *, int, int, bool, bool);
    static void SetTexturesCanDegrade(NiAVObject *, bool);
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A &, const NiMatrix3 &, NiPoint3A &);
    static NiNode *GenerateSphere(float, NiColorA, NiColorA, int, int);
    static BSGeometry *GenerateEllipsoid(const NiPoint3 &);
    static BSGeometry *GenerateCone(float, float, float, unsigned short, NiColorA, bool);
    static BSGeometry *GenerateBox(float, float, float, NiColorA, bool);
    static BSGeometry *GenerateUnscaledBox();
    static void MakePlanesForMinMaxBox(NiFrustumPlanes &, NiPoint3, NiPoint3, NiTransform &);
    static void RecursiveSetProjectedData(NiAVObject *, const NiColorA &, const NiColorA &);
    static void SetCameraFOV(NiCamera *, float, float, float);
    static void SetCameraFOV(BSSceneGraph *, float, bool, NiCamera *, bool);
    static void CombineSortedObjects(NiNode *, BSTriShape **, unsigned int, bool);
    static void TintGeometry(BSGeometry *, const NiColorA &, bool);
    static void UndoTintGeometry(BSGeometry *);
    static void AddNoLightingPropertyRecurse(NiAVObject *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void RecursiveSetPropertyWireframe(NiAVObject *, bool);
    static void KillSDM();
    static void RenderScenePreResolveDepth(NiCamera *, BSShaderAccumulator *, bool);
    static void EnableBloodDecalGeometry(NiAVObject *, bool);
    static NiAVObject *FindBloodDecalGeometry(NiAVObject *);
    static void SetWeaponBloodAmount(NiAVObject *, float);
    static void SetEditorAlphaTestRef(NiAVObject *, unsigned short);
    static short GetEditorAlphaTestRef(NiAVObject *);
    static bool IsCulled(NiAVObject *);
    static BSGeometry *GenerateHemisphere(float, NiColorA);
    static void RecursiveSetProjectedUVParams(NiAVObject *, const NiColorA &);
    static void RecursiveSetProjectedUVColor(NiAVObject *, const NiColorA &);
    static void InvalidateRenderPasses(NiAVObject *);
    static __m128 SetW(const __m128 &, const __m128 &);
    static void CombineObjectsTint(BSTriShape **, unsigned int, bool);
    static void PrepareObjectWithNoLightingRecurse(NiAVObject *);
};   // 0x1
