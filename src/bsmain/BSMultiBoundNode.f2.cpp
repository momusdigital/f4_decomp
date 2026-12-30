// Functions of bsmain/BSMultiBoundNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTObjectArray.h"
#include "types/NiCullingProcess.h"
#include "types/NiFrustumPlanes.h"
#include "types/NiCamera.h"
#include "types/NiVisibleArray.h"

// @f4 0x141cd8890  bsmain/BSMultiBoundNode.cpp:267
namespace ns_BSMultiBoundNode_OnVisible {


class NiObject
{
public:
    virtual ~NiObject();
    uint32_t m_uiRefCount;   // +0x8
};

class NiAVObject : public NiObject
{
public:
    void Cull(NiCullingProcess& kCuller);
    bool GetAppCulled() const { return ((m_uFlags >> 11) & 1) != 0; }

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags;       // +0x108
    uint64_t uiUserData;
    uint64_t unk118;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;   // +0x120
    uint64_t unk138;
};

class BSNiNode : public NiNode
{
};


class BSCullingProcess : public NiCullingProcess
{
public:
    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL,
        BSCP_CULL_ALLPASS,
        BSCP_CULL_ALLFAIL,
        BSCP_CULL_IGNOREMULTIBOUNDS,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE
    };

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t kRoomSharedMap_pTerminator;
    uint64_t unk140;
    uint64_t kRoomSharedMap_pTable;
    uint64_t pPortalGraphEntry;
    BSCPCullingType kCullMode;     // +0x158
};

class BSMultiBoundShape : public NiObject
{
public:
    enum CullResult
    {
        BS_CULL_UNTESTED,
        BS_CULL_VISIBLE,
        BS_CULL_CULLED
    };

    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v18(); virtual void v20(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void QType();
    virtual void QMultiBoundRadius(); virtual void v150(); virtual void v158();
    virtual bool WithinFrustum(NiFrustumPlanes& kPlanes);   // +0x160

    CullResult kCullResult;  // +0x10
};

class BSMultiBound : public NiObject
{
public:
    uint32_t uiBoundFrameCount;     // +0x10
    BSMultiBoundShape* spShape;     // +0x18
};

class IRendererResourceManager
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape(); virtual void IncRefTriShape(); virtual void DecRefTriShape(); virtual void v40(); virtual void v48();
    virtual void IncRefDynamicTriShape(); virtual void DecRefDynamicTriShape(); virtual void ConvertBSTriShapeToBSDynamicTriShape(); virtual void ApplyMaterials(); virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape(); virtual void IncRefParticleShape(); virtual void DecRefParticleShape(); virtual void CreateLineShape(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void IncRefLines(); virtual void DecRefLines(); virtual void IncRefDynamicLines();
    virtual void DecRefDynamicLines(); virtual void LoadTexture(); virtual void CreateStreamingTexture(); virtual void ReadStreamingTextureData(); virtual void CreateStreamingTextureArraySlice();
    virtual void ReadStreamingTextureDataToArraySlice(); virtual void FinishStreamingTexture(); virtual void IncRefTexture(); virtual void DecRefTexture(); virtual void GetTextureWidthHeight();
    virtual void GetTextureFormat(); virtual void UpdateTextureToDesiredMipLevel(); virtual void LoadUpgradeTextureData(); virtual void UpdateStreamingTextureToDesiredMipLevel(); virtual void FinishStreamingTextureUpgade();
    virtual void CreateVertexBuffer(); virtual void DecRefVertexBuffer(); virtual void CreateDefaultEffectShaderProperty(); virtual void v158(); virtual void v160();
    virtual void UpdateIndexBufferForInstancing(); virtual void FindIntersectionsTriShapeFastPath(); virtual void CreateTangentSpace();
    virtual float GetAccumTime();   // +0x180
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;

class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void OnVisible(NiCullingProcess& kCuller);

    BSMultiBound* spMultiBound;                     // +0x140
    BSCullingProcess::BSCPCullingType CullingMode;  // +0x148
    float fLastAccumTime;                           // +0x14c
};

// src: PC_PDB_2019 0x141cd8890
void BSMultiBoundNode::OnVisible(NiCullingProcess& kCuller)
{
    if (m_kChildren.m_usESize == 0)
        return;

    BSCullingProcess& kBSCuller = static_cast<BSCullingProcess&>(kCuller);
    BSCullingProcess::BSCPCullingType eOldMode = kBSCuller.kCullMode;

    if (!GetAppCulled()
        && eOldMode != BSCullingProcess::BSCP_CULL_ALLPASS
        && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS
        && spMultiBound)
    {
        BSMultiBoundShape* pShape = spMultiBound->spShape;
        int eResult = pShape->kCullResult;
        if (eOldMode == BSCullingProcess::BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE)
        {
            eResult = pShape->WithinFrustum(kCuller.m_kPlanes) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                                : BSMultiBoundShape::BS_CULL_CULLED;
        }
        else
        {
            float fAccumTime = IRendererResourceManager_pInstance->GetAccumTime();
            if (fAccumTime != fLastAccumTime)
            {
                fLastAccumTime = fAccumTime;
                eResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            }
        }

        switch (eResult)
        {
        case BSMultiBoundShape::BS_CULL_UNTESTED:
            {
                bool bVisible = spMultiBound->spShape->WithinFrustum(kCuller.m_kPlanes);
                spMultiBound->spShape->kCullResult = bVisible ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                              : BSMultiBoundShape::BS_CULL_CULLED;
                if (!bVisible)
                    return;
            }
            break;
        case BSMultiBoundShape::BS_CULL_VISIBLE:
            break;
        default:
            return;
        }
    }

    if (CullingMode == BSCullingProcess::BSCP_CULL_ALLPASS && eOldMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS)
        kBSCuller.kCullMode = BSCullingProcess::BSCP_CULL_ALLPASS;

    for (uint32_t i = 0; i < m_kChildren.m_usSize; ++i)
    {
        NiAVObject* pkChild = m_kChildren.m_pBase[i];
        if (pkChild)
            pkChild->Cull(kCuller);
    }

    kBSCuller.kCullMode = eOldMode;
}
}   // namespace ns_BSMultiBoundNode_OnVisible
