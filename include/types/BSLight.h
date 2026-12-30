// BSLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BSCullingProcess;
class BSFadeNode;
class BSGeometry;
class BSLensFlareRenderData;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class NiAVObject;
class NiBound;
class NiCamera;
class NiCullingProcess;
class NiLight;
class NiNode;
class NiPoint3;
class NiTexture;

class NiMatrix3;
class NiPoint3A;
class BSLight : public NiRefObject
{
public:
    // src: PC_PDB_2019
    enum eShape
    {
        BSL_SHAPE_NONE,
        BSL_SHAPE_SCREENQUAD,
        BSL_SHAPE_SPHERE,
        BSL_SHAPE_HEMISPHERE,
        BSL_SHAPE_OVOID,
        BSL_SHAPE_BOX,
        BSL_SHAPE_CONE,
    };

    virtual ~BSLight();
    virtual void SetLight(NiLight *);
    virtual bool GetIsShadowLight() const;
    virtual void GetProjection();
    unsigned int TestFrustumCull(NiCullingProcess &);
    void AddLightToRoomAndPortals(BSPortalGraphEntry *, BSMultiBoundRoom *, bool);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry *, BSMultiBoundRoom *);
    void AddObject(NiAVObject *, BSCullingProcess *, bool);
    void AddObjectCullVis(NiAVObject *, BSCullingProcess *, bool);
    void AddFadeNode(BSFadeNode *);
    void RemoveFadeNode(BSFadeNode *);
    void RemoveAllObjects();
    bool BoundWithinLightRadius(const NiBound &, NiLight *, float) const;
    NiLight *GetLight() const;
    float GetLuminanceAtPoint(const NiPoint3 &, NiLight *);
    float GetLuminanceToBound(NiBound *);
    float CalculateLuminanceToBound(const NiBound *) const;
    float GetLODDimmer() const;
    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void ClearRenderPasses();
    void SetFrustumFOV(float, float, NiCamera *, float, float);
    void RemoveFromPortalGraph();
    bool QAffectWater();
    void SetShape(int, float, float, float, float, float, float);
    NiPointer<BSGeometry> QRenderGeometry() const;
    void UpdateGoboProjection();
    void CreateConeGeometry();
    void ParseObjectAddRadiusRec(NiAVObject *, BSCullingProcess *, bool);
    void ParseObjectAddRadius(NiAVObject *, BSCullingProcess *, bool);
    void ParseObjectRemove(NiNode *);
    bool FrustumFrustumIntersection(const NiCamera *, NiCamera *);
    void UpdateGeometryForShadowLight_Recurse(NiAVObject *);

    float fLODDimmer;   // 0x10
    float fLuminance;   // 0x14
    unsigned int usFrustumCull;   // 0x18
    __declspec(align(8)) uint8_t kGoboProjection[0x40];   // DirectX::XMFLOAT4X4A, 0x20
    NiMatrix3 kShapeRotation;   // 0x60
    NiPoint3A bPointPosition;   // 0x90
    union
    {
        float fCenterAndHalfExtents[6];   // 0xa0
        float fRadius;   // 0xa0
        float fSpotParam[2];   // 0xa0
    };
    NiPointer<NiLight> spLight;   // 0xb8
    __declspec(align(8)) uint8_t lFadeNodeList[0x20];   // FadeNodeListT<NiPointer<BSFadeNode> >, 0xc0
    BSSpinLock FadeNodeListLock;   // 0xe0
    void *kGeomListFence;   // 0xe8
    BSTArray<BSMultiBoundNode *,BSTArrayHeapAllocator> kMultiboundRooms;   // 0xf0
    BSTArray<BSPortal *,BSTArrayHeapAllocator> kPortals;   // 0x108
    BSTArray<NiNode *,BSTArrayHeapAllocator> kProcessedNodes;   // 0x120
    BSPortalGraph *pPortalGraph;   // 0x138
    BSCullingProcess *pCullingProcess;   // 0x140
    NiPointer<BSGeometry> spGeometry;   // 0x148
    NiPointer<NiCamera> spCamera;   // 0x150
    NiPointer<NiTexture> spGoboTexture;   // 0x158
    unsigned int uiAddFadeNodeLock;   // 0x160
    unsigned int LensFlareLastFrame;   // 0x164
    unsigned int LensFlareFrameCount;   // 0x168
    unsigned int LensFlareIndex;   // 0x16c
    bool bPointLight;   // 0x170
    bool bAmbientLight;   // 0x171
    bool bDynamicLight;   // 0x172
    bool bPortalStrict;   // 0x173
    bool bShowDebugTexture;   // 0x174
    bool bAffectLand;   // 0x175
    bool bAffectWater;   // 0x176
    bool bLODFade;   // 0x177
    bool bSpecular;   // 0x178
    bool bAttenuationOnly;   // 0x179
    bool bIgnoreRoughness;   // 0x17a
    bool bIgnoreRim;   // 0x17b
    bool bOccluded;   // 0x17c
    bool bStencilVolume;   // 0x17d
    bool bTemporary;   // 0x17e
    int kShape;   // 0x180
    BSLensFlareRenderData *pLensFlare;   // 0x188

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddFadeNodeLocked(BSFadeNode *);
    void RemoveObject(NiAVObject *);
    static void InitSDM();
    static void KillSDM();
    NiPoint3A GetDynamicPosition() const;
    bool QAffectLand();
    void SetOccluded(bool);
    float QFalloffPower() const;
    float QCosSpotlightAngle() const;
    void SetShapeCenterAndScale(float, float, float, float, float, float);
    const NiMatrix3 &QShapeRotation() const;
};   // 0x190
