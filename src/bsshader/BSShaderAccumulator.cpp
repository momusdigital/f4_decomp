// Functions of bsshader/BSShaderAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "NiRefObject.h"
#include <type_traits>
#include <float.h>
#include "BSTArray.h"
#include "shared/RenderTargetManager.h"
#include "NiTransform.h"
#include "shared/NiColorA.h"
#include "fields/BSShaderAccumulator.h"
#include "types/BSEffectShaderData.h"
#include "types/NiRTTI.h"
#include "NiObject.h"
#include "types/BSGeometry.h"
#include "types/BSShaderProperty.h"
#include "types/NiCamera.h"
#include "types/BSShaderPropertyLightData.h"
#include "types/NiAlphaProperty.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/BSFadeNode.h"
#include "types/SunOcclusionTest.h"
#include "types/BSRenderPass.h"
#include "types/ImageSpaceEffectRefraction.h"
#include "enums/BSGraphics.h"
#include "types/BSShaderManager.h"

// @f4 0x14282cdd0  bsshader/BSShaderAccumulator.cpp:164
namespace ns_BSShaderAccumulator_dtor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char BSGraphics_gRenderer[];                         // BSGraphics::Renderer instance

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

void BSGraphics_Renderer_DestroyOcclusionQuery(void* renderer, void* query) throw();   // BSGraphics::Renderer::DestroyOcclusionQuery

class NiAlphaAccumulator_dtor_
{
public:
    virtual ~NiAlphaAccumulator_dtor_() throw();
    char pad08[0x58 - 0x8];
};

class BSBatchRenderer
{
public:
    virtual ~BSBatchRenderer() throw();
    char pad08[0x480 - 0x8];
};

class BSLight
{
public:
    virtual ~BSLight();
    virtual void DeleteThis() throw();
    volatile long refCount;           // 0x08
};

struct SunOcclusionTest
{
    void* query;                       // 0x00
    char pad08[0x18 - 0x8];
};

struct NiPointer_BSLight
{
    BSLight* ptr;
    NiPointer_BSLight& operator=(int) { BSLight* old = ptr; if (old) { ptr = 0; if (AtomicDecrement(&old->refCount) == 0) old->DeleteThis(); } return *this; }
    ~NiPointer_BSLight() { BSLight* p = ptr; if (p && AtomicDecrement(&p->refCount) == 0) p->DeleteThis(); }
};

class BSShaderAccumulator : public NiAlphaAccumulator_dtor_
{
public:
    virtual ~BSShaderAccumulator() throw();

    char pad58[0x68 - 0x58];
    SunOcclusionTest pSunTests[3];                 // 0x68
    char padB0[0xc8 - 0xb0];
    BSBatchRenderer BatchRenderer;   // 0xc8
    char pad548[0x568 - 0x548];
    NiPointer_BSLight spShadowLight;               // 0x568
};

// src: PC_PDB_2019 0x14282cdd0
BSShaderAccumulator::~BSShaderAccumulator() throw()
{
    ScopedMemoryContext context(0x1e);
    for (int i = 0; i < 3; ++i)
    {
        if (pSunTests[i].query)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(BSGraphics_gRenderer, pSunTests[i].query);
            pSunTests[i].query = 0;
        }
    }
    spShadowLight = 0;
}
}   // namespace ns_BSShaderAccumulator_dtor

// @f4 0x14282cec0  bsshader/BSShaderAccumulator.cpp:187
namespace ns_BSShaderAccumulator_StartAccumulating {
class NiCamera;
struct BSShaderAccumulator {
    uint64_t unk00;
    uint64_t unk08;
    void* m_pkCamera;
};

void BSShaderAccumulator_StartAccumulating(BSShaderAccumulator* self, void* apCamera) {
    self->m_pkCamera = apCamera;
}
}   // namespace ns_BSShaderAccumulator_StartAccumulating

// @f4 0x14282ced0  bsshader/BSShaderAccumulator.cpp:225
namespace ns_BSShaderAccumulator_RegisterObject {
// src: PC_PDB_2019 0x14282ced0

class NiProperty {
public:
    uint8_t pad[0x60];
    uint32_t uiField60;
};

class NiAVObject {
public:
    virtual void* VFunc0();
    virtual void* DeleteThis();
    virtual const void* GetRTTI();
    virtual void* VFunc3();
    virtual void* VFunc4();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();

    uint8_t pad[0x100];
    uint64_t uiFlags;
    uint8_t pad2[0x10];

    bool HasFlag35() const { return (uiFlags >> 35) & 1; }
};

class BSGeometry : public NiAVObject {
public:
    uint8_t pad3[0x10];
    NiProperty* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
};

class NiAlphaAccumulator {
public:
    virtual ~NiAlphaAccumulator();
    uint8_t pad[0x558];
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    int32_t eRenderMode;
    uint8_t pad2[0x2c];

    virtual bool RegisterObject(BSGeometry* apGeometry);
};

namespace BSMTAManager {
    bool QEnabled();
    void RegisterObject(BSGeometry* apGeometry);
}

extern "C" bool BSMTAManager_QIsCollecting();
extern "C" const uint8_t BSInstanceGroup_ms_RTTI;
extern "C" const uint8_t NVFlex_DebrisInstanceGroup_ms_RTTI;
extern "C" uint32_t BSShaderManager_St_uiFrameCount;
typedef bool (*RegisterFunc)(BSShaderAccumulator*, BSGeometry*, NiProperty*);
extern "C" RegisterFunc BSShaderAccumulator_pRegisterObjectFunc[];

bool BSShaderAccumulator::RegisterObject(BSGeometry* apGeometry) {
    if (BSMTAManager::QEnabled() && BSMTAManager_QIsCollecting()) {
        BSMTAManager::RegisterObject(apGeometry);
        return true;
    }

    NiProperty* prop = apGeometry->spProperties[1];
    if (prop) {
        if (apGeometry->pRendererData != nullptr ||
            apGeometry->spSkinInstance != nullptr ||
            apGeometry->IsParticlesGeom() != nullptr ||
            apGeometry->GetRTTI() == &BSInstanceGroup_ms_RTTI ||
            apGeometry->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI)
        {
            if (apGeometry->HasFlag35()) {
                apGeometry->spProperties[1]->uiField60 = BSShaderManager_St_uiFrameCount;
            } else {
                return BSShaderAccumulator_pRegisterObjectFunc[eRenderMode](this, apGeometry, prop);
            }
        }
    }

    return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject

// @f4 0x14282cfd0  bsshader/BSShaderAccumulator.cpp:1121
namespace ns_BSShaderAccumulator_FinishAccumulating {
class BSShaderAccumulator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void RegisterObject();
    virtual void First();   // slot 46
    virtual void Second();  // slot 47
};

// Calls slots 46 and 47.
void BSShaderAccumulator_FinishAccumulating(BSShaderAccumulator* object)
{
    object->First();
    object->Second();
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating

// @f4 0x14282d000  bsshader/BSShaderAccumulator.cpp:397
namespace ns_BSShaderAccumulator_RegisterObject_Standard {
class NiRTTI;
class BSGeometry;
class BSMultiIndexTriShape;
class BSRenderPass;
class BSShaderAccumulator;


class NiColorA {
public:
    float r, g, b, a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
};

namespace BSGraphics {
class Texture;
class TriShape;

class Renderer {
public:
    void RegisterForMergeInstancedZPrePass(const BSMergeInstancedTriShape* apMergeInstancedTriShape, unsigned int aNumIndices,
                                           unsigned short aCullMode, unsigned short aDepthBiasMode);
    void RegisterForZPrePass(bool abFirstPerson, const TriShape* apTriShape, unsigned int auiNumIndices, const NiTransform* apTransform,
                             unsigned short aCullMode, BSGeometrySegmentData* apSegmentData, unsigned short aDepthBiasMode);
    void RegisterForAlphaTestMergeInstancedZPrePass(const BSMergeInstancedTriShape* apMergeInstancedTriShape, unsigned int aNumIndices,
                                                    const Texture* apTexture, const NiAlphaProperty* apAlpha, unsigned short aCullMode,
                                                    unsigned int aClampMode, unsigned short aDepthBiasMode,
                                                    const NiColorA& arTexCoordTransform);
    void RegisterForAlphaTestZPrePass(bool abFirstPerson, const TriShape* apTriShape, unsigned int auiNumIndices,
                                      const NiTransform* apTransform, unsigned short aCullMode, BSGeometrySegmentData* apSegmentData,
                                      const Texture* apTexture, const NiAlphaProperty* apAlpha, unsigned int aClampMode,
                                      unsigned short aDepthBiasMode, const NiColorA& arTexCoordTransform);
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int BSShaderManager_St_uiFrameCount;
extern unsigned int BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern NiRTTI NVFlex_DebrisInstanceGroup_ms_RTTI;
extern NiRTTI BSInstanceGroup_ms_RTTI;

class NiTexture : public NiRefObject {
public:
    BSGraphics::Texture* GetRendererTexture() const { return pRendererTexture; }

    unsigned char textureData[0x28];
    BSGraphics::Texture* pRendererTexture;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    unsigned int m_uiRefCount;
    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned char materialData[0x70 - 0x2c];
    unsigned int eTextureClampMode;
};


class BSShaderProperty : public NiRefObject {
public:
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
    };
    enum EShaderPropertyFlag { BSSP_TWO_SIDED = 36 };

    virtual void GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void Update();
    virtual void SetupGeometry();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry* apGeom);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty* apProp);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha() const;
    virtual void GetRootName() const;
    virtual int ForEachTexture();
    virtual int QShader() const;
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture() const;

    bool GetFlag(EShaderPropertyFlag aeFlag) const { return (ulFlags & (1ui64 << aeFlag)) > 0; }
    BSShaderMaterial* GetMaterial() const { return pMaterial; }
    BSShaderPropertyLightData* GetLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }

    unsigned char propertyData[0x28 - 0x10];
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
};

class BSGeometry : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void IsNode() const;
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody() const;
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LinkObject();
    virtual void unresolved_vfunc_28();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void GetBlockAllocationSize() const;
    virtual void PostLinkObject();
    virtual void GetStreamableRTTI() const;
    virtual void SetGroup();
    virtual void GetGroup() const;
    virtual void IsNiControllerManager();
    virtual void unresolved_vfunc_39();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData();
    virtual void GetRenderableTris();
    virtual void GetRenderableTrisForLOD();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    const NiTransform& GetWorldTransform() const { return *(const NiTransform*)m_kWorld; }
    NiAlphaProperty* GetAlphaProperty() const { return spProperties[0]; }
    BSGraphics::TriShape* GetRendererData() const { return pRendererData; }

    unsigned char objectData[0x70 - 0x10];
    unsigned char m_kWorld[0x40];
    unsigned char boundData[0x130 - 0xb0];
    NiAlphaProperty* spProperties[2];
    void* spSkinInstance;
    BSGraphics::TriShape* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

class BSMultiIndexTriShape : public BSGeometry {
public:
    unsigned char shapeData[0x1c0 - 0x160];
    BSShaderProperty* spAdditionalShaderProperty;
};

class BSInstanceGroup {
public:
    BSShaderProperty::RenderPassArray* GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
};

namespace NVFlex {
class DebrisInstanceGroup {
public:
    BSShaderProperty::RenderPassArray* GetRenderPasses(unsigned int auiRenderMode, BSShaderAccumulator* apAccumulator);
};
}

class BSRenderPass {
public:
    unsigned char passHeader[0x10];
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char passData[0x38 - 0x20];
    BSRenderPass* pNext;
    unsigned char passLights[0x48 - 0x40];
    unsigned int uiNumIndices;
    unsigned char ucAccumulationHint;
    unsigned char ucDepthBiasMode;
};

class BSBatchRenderer {
public:
    enum GEOMETRY_GROUP_ENUM { GROUP_NONE = -1 };
    void RegisterAlphaPass(BSRenderPass* apRenderPass);
    void RegisterPassGeometryGroup(BSRenderPass* apRenderPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAddToFront);
    void* pVTable;
    unsigned char rendererData[0x478];
};

class ShadowSceneNode;
class BSShaderAccumulator {
public:
    static bool RegisterObject_Standard(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);

    bool GetFirstPerson() const { return b1stPerson; }

    unsigned char accumulatorData[0xb0];
    bool b1stPerson;
    bool bZPrePass;
    float kSilhouetteColor[4];
    bool bRenderDecals;
    BSBatchRenderer BatchRenderer;
    unsigned int uicurrentPass;
    unsigned int icurrentBucket;
    bool bcurrentActiveA;
    ShadowSceneNode* pActiveShadowSceneNode;
    unsigned int eRenderMode;
};

// src: PC_PDB_2019 0x14282d000
bool BSShaderAccumulator::RegisterObject_Standard(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    BSMultiIndexTriShape* pMultiIndexTriShape = apGeometry->IsMultiIndexTriShape();
    unsigned int uiLightListChanged = 0;
    if (pMultiIndexTriShape) {
        BSShaderPropertyLightData* pLightData = apShaderProp->GetLightData();
        if (pLightData)
            uiLightListChanged = pLightData->uiLightListChanged;
    }

    BSShaderProperty::RenderPassArray* pRenderPasses;
    if (apGeometry->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI)
        pRenderPasses = ((NVFlex::DebrisInstanceGroup*)apGeometry)->GetRenderPasses(apAccumulator->eRenderMode, apAccumulator);
    else if (apGeometry->GetRTTI() == &BSInstanceGroup_ms_RTTI)
        pRenderPasses = ((BSInstanceGroup*)apGeometry)->GetRenderPasses(apAccumulator->eRenderMode, apAccumulator);
    else
        pRenderPasses = apShaderProp->GetRenderPasses(apGeometry, apAccumulator->eRenderMode, apAccumulator);

    if (pRenderPasses && pRenderPasses->pPassList) {
        apShaderProp->uiLastAccumTime = BSShaderManager_St_uiFrameCount;
        for (BSRenderPass* pPass = pRenderPasses->pPassList; pPass; pPass = pPass->pNext) {
            if (pPass->uiNumIndices == 0xffffffff)
                continue;
            switch (pPass->ucAccumulationHint) {
            case 1:
                apAccumulator->BatchRenderer.RegisterAlphaPass(pPass);
                break;
            case 2:
                if (apAccumulator->bRenderDecals)
                    apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)3, true);
                break;
            case 3:
                if (apAccumulator->bRenderDecals)
                    apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)4, false);
                break;
            case 4:
                break;
            case 5:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)5, false);
                break;
            case 6:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)6, false);
                break;
            case 7:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)0, false);
                break;
            case 8:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)1, false);
                break;
            case 9:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)7, false);
                break;
            case 11:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)9, false);
                break;
            case 13:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)10, false);
                break;
            case 28:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)21, true);
                break;
            case 27:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)21, false);
                break;
            case 29:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)22, false);
                break;
            case 14:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)11, true);
                break;
            case 15:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)11, false);
                break;
            case 16:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)12, false);
                break;
            case 17:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)8, false);
                break;
            case 18:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)13, false);
                break;
            case 19:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)14, false);
                break;
            case 20:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)14, true);
                break;
            case 22:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)15, true);
                break;
            case 23:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)18, true);
                break;
            case 24:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)19, true);
                break;
            case 25: {
                BSMergeInstancedTriShape* pMergeInstanced = pPass->pGeometry->IsBSMergeInstancedTriShape();
                if (pMergeInstanced) {
                    BSGraphics_gRenderer.RegisterForMergeInstancedZPrePass(
                        pMergeInstanced, pPass->uiNumIndices,
                        pPass->pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1, pPass->ucDepthBiasMode);
                } else {
                    BSGraphics_gRenderer.RegisterForZPrePass(
                        apAccumulator->GetFirstPerson(), pPass->pGeometry->GetRendererData(), pPass->uiNumIndices,
                        &pPass->pGeometry->GetWorldTransform(),
                        pPass->pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pPass->pGeometry->GetSegmentData(), pPass->ucDepthBiasMode);
                }
                break;
            }
            case 26: {
                BSMergeInstancedTriShape* pMergeInstanced = pPass->pGeometry->IsBSMergeInstancedTriShape();
                BSShaderProperty* pShaderProperty = pPass->pShaderProperty;
                NiColorA texCoordTransform;
                BSShaderMaterial* pMaterial = pShaderProperty->pMaterial;
                if (pMaterial) {
                    texCoordTransform.r = pMaterial->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
                    texCoordTransform.g = pMaterial->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
                    texCoordTransform.b = pMaterial->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
                    texCoordTransform.a = pMaterial->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
                } else {
                    texCoordTransform.r = 0.0f;
                    texCoordTransform.g = 0.0f;
                    texCoordTransform.b = 1.0f;
                    texCoordTransform.a = 1.0f;
                }
                if (pMergeInstanced) {
                    BSGraphics_gRenderer.RegisterForAlphaTestMergeInstancedZPrePass(
                        pMergeInstanced, pPass->uiNumIndices, pShaderProperty->GetBaseTexture()->GetRendererTexture(),
                        pPass->pGeometry->GetAlphaProperty(),
                        pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pShaderProperty->GetMaterial()->eTextureClampMode, pPass->ucDepthBiasMode, texCoordTransform);
                } else {
                    BSGraphics_gRenderer.RegisterForAlphaTestZPrePass(
                        apAccumulator->GetFirstPerson(), pPass->pGeometry->GetRendererData(), pPass->uiNumIndices,
                        &pPass->pGeometry->GetWorldTransform(),
                        pShaderProperty->GetFlag(BSShaderProperty::BSSP_TWO_SIDED) ? 0 : 1,
                        pPass->pGeometry->GetSegmentData(), pShaderProperty->GetBaseTexture()->GetRendererTexture(),
                        pPass->pGeometry->GetAlphaProperty(), pShaderProperty->GetMaterial()->eTextureClampMode,
                        pPass->ucDepthBiasMode, texCoordTransform);
                }
                break;
            }
            default:
                apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, BSBatchRenderer::GROUP_NONE, false);
                break;
            }
        }

        if (pMultiIndexTriShape) {
            BSShaderProperty* pAdditionalProperty = pMultiIndexTriShape->spAdditionalShaderProperty;
            if (pAdditionalProperty) {
                pAdditionalProperty->GetLightData()->uiLightListChanged = uiLightListChanged;
                BSShaderProperty::RenderPassArray* pAdditionalPasses =
                    pAdditionalProperty->GetRenderPasses(apGeometry, apAccumulator->eRenderMode, apAccumulator);
                if (pAdditionalPasses) {
                    for (BSRenderPass* pPass = pAdditionalPasses->pPassList; pPass; pPass = pPass->pNext) {
                        pPass->ucAccumulationHint = 12;
                        apAccumulator->BatchRenderer.RegisterPassGeometryGroup(pPass, (BSBatchRenderer::GEOMETRY_GROUP_ENUM)2, true);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_Standard

// @f4 0x14282d670  bsshader/BSShaderAccumulator.cpp:306
uint64_t BSPointerAllocator_Allocate(uint64_t);

uint8_t BSShaderAccumulator_RegisterObject_Interface(uint64_t apAccumulator, uint64_t apGeometry)
{
    const uint64_t callResult251 = BSPointerAllocator_Allocate((apAccumulator + 0x28));
    *reinterpret_cast<uint64_t*>(callResult251 + 0x10) = apGeometry;
    *reinterpret_cast<uint64_t*>(callResult251) = 0;
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(apAccumulator + 0x20);
    *reinterpret_cast<uint64_t*>(callResult251 + 0x8) = value411;
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(apAccumulator + 0x20);
    if (!(value491 == 0)) {
        *reinterpret_cast<uint64_t*>(value491) = callResult251;
    } else {
        *reinterpret_cast<uint64_t*>(apAccumulator + 0x18) = callResult251;
    }
    *reinterpret_cast<uint32_t*>(apAccumulator + 0x28) = (*reinterpret_cast<const uint32_t*>(apAccumulator + 0x28) + 1);
    *reinterpret_cast<uint64_t*>(apAccumulator + 0x20) = callResult251;
    return 1;
}

// @f4 0x14282d6e0  bsshader/BSShaderAccumulator.cpp:330
// Same code as 0x1418d1c10 (matched). Original name unknown.

bool BSShaderAccumulator_RegisterObject_Frozen()
{
    return true;
}

// @f4 0x14282d6f0  bsshader/BSShaderAccumulator.cpp:358
namespace ns_BSShaderAccumulator_RegisterObject_ScreenSplatter {
extern uint32_t BSShaderManager_St_uiFrameCount;
void BSBatchRenderer_RegisterPassGeometryGroup(uint64_t, uint64_t, uint32_t, uint64_t);

bool BSShaderAccumulator_RegisterObject_ScreenSplatter(int64_t apAccumulator,uint64_t apGeometry,int64_t *apShaderProp)
{
  int64_t value1;
  int64_t *value2;

  value2 = (int64_t *)
           (*(uint64_t (**)(uint64_t,uint64_t,uint64_t,uint64_t))(*apShaderProp + 0x158))((uint64_t)(apShaderProp), (uint64_t)(apGeometry), (uint64_t)(*(uint32_t *)&((fields::BSShaderAccumulator *)apAccumulator)->eRenderMode), (uint64_t)(apAccumulator))
  ;
  if ((value2 != (int64_t *)0x0) && (*value2 != 0)) {
    *(uint32_t *)(apShaderProp + 0xc) = BSShaderManager_St_uiFrameCount;
    for (value1 = *value2; value1 != 0; value1 = *(int64_t *)(value1 + 0x38)) {
      if (*(int *)(value1 + 0x48) != -1) {
        BSBatchRenderer_RegisterPassGeometryGroup((uint64_t)(apAccumulator + 200), (uint64_t)(value1), (uint32_t)(0xffffffff), (uint64_t)(0));
      }
    }
  }
  return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_ScreenSplatter

// @f4 0x14282d770  bsshader/BSShaderAccumulator.cpp:776
namespace ns_BSShaderAccumulator_RegisterObject_LocalMap {
extern const float real_42c80000;

struct BSShaderProperty
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual int QShader();

    char data[0x28];
    uint64_t ulFlags;
};

struct BSGeometry
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();

    char data[0x124];
    float kModelBound_m_fRadius;
};

struct Context;

bool BSShaderAccumulator_RegisterObject_Standard(Context* context, BSGeometry* target, BSShaderProperty* source);

bool BSShaderAccumulator_RegisterObject_LocalMap(Context* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    if (apGeometry->kModelBound_m_fRadius < real_42c80000)
        return true;

    if (apShaderProp->QShader() == 0)
        return true;

    if (apGeometry->IsTriShape() == 0)
        return true;

    if ((apShaderProp->ulFlags & 0x4000000000000ULL) > 0)
        return true;

    return BSShaderAccumulator_RegisterObject_Standard(apAccumulator, apGeometry, apShaderProp);
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_LocalMap

// @f4 0x14282d800  bsshader/BSShaderAccumulator.cpp:799
namespace ns_BSShaderAccumulator_RegisterObject_ShadowMapOrMask {


extern NiRTTI NVFlex_DebrisInstanceGroup_ms_RTTI;
extern NiRTTI BSInstanceGroup_ms_RTTI;
extern uint32_t BSShaderManager_St_uiFrameCount;

// One render pass in a shader property's pass list.
struct RenderPass {
    uint8_t unk00[0x38];
    RenderPass* next;  // 38
    uint8_t unk40[0xc];
    uint8_t technique;  // 4C
};

// Pass list returned when an object is registered.
struct RenderPassArray {
    RenderPass* head;
};

struct BSShaderAccumulator;

// Shader property of a geometry; slot 44 builds its render passes.
class BSShaderProperty {
public:
    virtual ~BSShaderProperty();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void Unk2B();
    virtual RenderPassArray* GetRenderPasses(NiObject* geometry, uint32_t renderMode, BSShaderAccumulator* accumulator);

    uint8_t unk08[0x28];
    uint64_t ulFlags;  // 30
    uint8_t unk38[0x28];
    uint32_t uiLastAccumTime;  // 60
};

RenderPassArray* NVFlex_DebrisInstanceGroup_GetRenderPasses_uint(NiObject* geometry, uint32_t renderMode, BSShaderAccumulator* accumulator);
RenderPassArray* BSInstanceGroup_GetRenderPasses(NiObject* geometry, uint32_t renderMode, BSShaderAccumulator* accumulator);

// Batch renderer the passes are queued on.
struct BSBatchRenderer {
    void BSBatchRenderer_RegisterPassGeometryGroup(RenderPass* pass, int32_t group, bool alphaTest);
};

struct BSShaderAccumulator {
    uint8_t unk000[0xc8];
    BSBatchRenderer batchRenderer;  // C8
    uint8_t unk0c9[0x497];
    uint32_t eRenderMode;  // 560

    bool BSShaderAccumulator_RegisterObject_ShadowMapOrMask(NiObject* geometry, BSShaderProperty* property);
};

// Collects the render passes of a geometry and queues each of them.
bool BSShaderAccumulator::BSShaderAccumulator_RegisterObject_ShadowMapOrMask(NiObject* apGeometry, BSShaderProperty* apShaderProp)
{
    if ((apShaderProp->ulFlags & 0x4000000) > 0)
        return true;
    RenderPassArray* passes;
    if (apGeometry && apGeometry->GetRTTI() == &NVFlex_DebrisInstanceGroup_ms_RTTI)
        passes = NVFlex_DebrisInstanceGroup_GetRenderPasses_uint(apGeometry, eRenderMode, this);
    else if (apGeometry && apGeometry->GetRTTI() == &BSInstanceGroup_ms_RTTI)
        passes = BSInstanceGroup_GetRenderPasses(apGeometry, eRenderMode, this);
    else
        passes = apShaderProp->GetRenderPasses(apGeometry, eRenderMode, this);
    if (passes && passes->head) {
        apShaderProp->uiLastAccumTime = BSShaderManager_St_uiFrameCount;
        for (RenderPass* pass = passes->head; pass; pass = pass->next) {
            if (pass->technique == 0xb)
                batchRenderer.BSBatchRenderer_RegisterPassGeometryGroup(pass, 9, false);
            else
                batchRenderer.BSBatchRenderer_RegisterPassGeometryGroup(pass, -1, false);
        }
    }
    return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_ShadowMapOrMask

// @f4 0x14282d900  bsshader/BSShaderAccumulator.cpp:954
namespace ns_BSShaderAccumulator_RegisterObject_LODOnly {
// BSShaderAccumulator::RegisterObject_LODOnly
// src: PC_PDB_2019 0x14282d900

class BSShaderProperty;

class BSRenderPass
{
public:
	uint8_t       pad00[0x38];
	BSRenderPass* nextPass;			// 0x38
	uint8_t       pad40[0x08];		// 0x40
	int32_t       passIndex;		// 0x48
	uint8_t       geometryGroup;	// 0x4C
	uint8_t       pad4D[0x03];		// 0x4D
};

class BSBatchRenderer
{
public:
	enum GEOMETRY_GROUP_ENUM
	{
		GEOMETRY_GROUP_OPAQUE = 0,
		GEOMETRY_GROUP_ALPHA  = 1,
	};

	void RegisterPassGeometryGroup(BSRenderPass* apPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAttrGroup);
};

class BSShaderAccumulator
{
public:
	uint8_t         pad000[0xC8];
	BSBatchRenderer batchRenderer;	// 0xC8
	uint8_t         pad0C9[0x497];	// 0xC9..0x55F
	uint32_t        currentGroup;	// 0x560
	uint8_t         pad564[0x04];	// 0x564

	static bool RegisterObject_LODOnly(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

class BSShaderProperty
{
public:
	struct RenderPassArray
	{
		BSRenderPass* head;	// 0x00
	};

	virtual void vfunc00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void vfunc03();
	virtual void vfunc04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void Type();
	virtual void Update();
	virtual void SetupGeometry();
	virtual RenderPassArray* GetRenderPassArray(BSGeometry* apGeometry, uint32_t auiGroup, BSShaderAccumulator* apAccumulator);
};

bool BSShaderAccumulator::RegisterObject_LODOnly(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
	uint32_t uiGroup = apAccumulator->currentGroup;
	BSShaderProperty::RenderPassArray* pPasses = apShaderProp->GetRenderPassArray(apGeometry, uiGroup, apAccumulator);
	BSRenderPass* pPass = pPasses != 0 ? pPasses->head : 0;
	if (pPass == 0) return true;
	while (pPass != 0)
	{
		if (pPass->passIndex != -1)
		{
			BSBatchRenderer::GEOMETRY_GROUP_ENUM eGroup;
			switch (pPass->geometryGroup)
			{
			case 7:
				eGroup = BSBatchRenderer::GEOMETRY_GROUP_OPAQUE;
				break;
			case 8:
				eGroup = BSBatchRenderer::GEOMETRY_GROUP_ALPHA;
				break;
			default:
				goto next;
			}
			apAccumulator->batchRenderer.RegisterPassGeometryGroup(pPass, eGroup, false);
		}
	next:
		pPass = pPass->nextPass;
	}
	return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_LODOnly

// @f4 0x14282d980  bsshader/BSShaderAccumulator.cpp:1024
namespace ns_BSShaderAccumulator_RegisterObject_VatsMask {
// src: PC_PDB_2019 0x14282d980
class BSRenderPass { public: char pad0[0x48]; int field48; };
class BSShaderAccumulator
{
public:
    static bool RegisterObject_VatsMask(BSShaderAccumulator*, BSGeometry*, BSShaderProperty*);
};
namespace BSBatchRenderer { class GeometryGroup { public: void RegisterPass(BSRenderPass*, bool, bool); }; }
struct Accum { char pad0[0x4a0]; void* vatsGroup; void* normalGroup; char pad1[0xb0]; int eRenderMode; };
struct Prop { char pad0[0x30]; unsigned __int64 ulFlags; };
extern "C" char BSShaderManager_St_bEffectShaderVATSHighlight;

bool BSShaderAccumulator::RegisterObject_VatsMask(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    bool vats = ((Accum*)apAccumulator)->eRenderMode == 0x23;
    bool hasProp = apGeometry ? (((void* (*)(void*))(*(void***)apGeometry)[0x1d8/8])(apGeometry) != 0) : false;
    bool bitSet = ((apShaderProp)->ulFlags & 0x0800000000000000ull) > 0;
    if (!BSShaderManager_St_bEffectShaderVATSHighlight && ((int (*)(void*))(*(void***)apShaderProp)[0x1b0/8])(apShaderProp) == 0) return true;
    if (!hasProp && !bitSet) return true;
    BSRenderPass* pass = ((BSRenderPass* (*)(void*, void*))(*(void***)apShaderProp)[0x170/8])(apShaderProp, apGeometry);
    if (!pass || pass->field48 == -1) return true;
    __int64 idx = vats ? -1 : 0;
    void** groups = &((Accum*)apAccumulator)->normalGroup;
    void* group = groups[idx];
    ((BSBatchRenderer::GeometryGroup*)group)->RegisterPass(pass, false, false);
    return true;

}
}   // namespace ns_BSShaderAccumulator_RegisterObject_VatsMask

// @f4 0x14282da60  bsshader/BSShaderAccumulator.cpp:1050
namespace ns_BSShaderAccumulator_RegisterObject_VatsQuery {
struct BSGeometry;
struct BSShaderProperty;
struct BSRenderPass;

struct BSGeometryVTable
{
    void* pad0[0x1d8 / 8];
    BSRenderPass* (*GetRenderPass)(BSGeometry*);
};

struct BSGeometry
{
    BSGeometryVTable* vptr;
};

struct BSShaderPropertyVTable
{
    void* pad0[0x170 / 8];
    BSRenderPass* (*GetRenderPass)(BSShaderProperty*, BSGeometry*);
};

struct BSShaderProperty
{
    BSShaderPropertyVTable* vptr;
    uint8_t pad08[0x28];
    uint64_t ulFlags;
};

struct BSRenderPass
{
    uint8_t pad0[0x48];
    int32_t iPass;
};

struct BSBatchRendererGeometryGroup;

extern "C" void BSBatchRenderer_GeometryGroup_RegisterPass(void* group, BSRenderPass* pass, bool first, bool second);

struct BSShaderAccumulator
{
    uint8_t pad0[0x4a0];
    BSBatchRendererGeometryGroup* pGeometryGroup;

    static bool RegisterObject_VatsQuery(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

// src: PC_PDB_2019 0x14282da60
bool BSShaderAccumulator::RegisterObject_VatsQuery(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp)
{
    if (apGeometry != nullptr)
    {
        if (apGeometry->vptr->GetRenderPass(apGeometry) != nullptr)
        {
            goto registerPass;
        }
    }
    if ((apShaderProp->ulFlags & 0x0800000000000000ull) <= 0)
    {
        return true;
    }

registerPass:
    BSRenderPass* pRenderPass = apShaderProp->vptr->GetRenderPass(apShaderProp, apGeometry);
    if (pRenderPass == nullptr || pRenderPass->iPass == -1)
    {
        return true;
    }
    BSBatchRenderer_GeometryGroup_RegisterPass(apAccumulator->pGeometryGroup, pRenderPass, false, false);
    return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_VatsQuery

// @f4 0x14282daf0  bsshader/BSShaderAccumulator.cpp:873
namespace ns_BSShaderAccumulator_RegisterObject_OcclusionMap {
// src: PC_PDB_2019 0x14282daf0
// Stand-ins for engine types that the shared headers do not define.
struct BSShaderAccumulator;
struct BSGeometry;
struct BSShaderProperty;
struct RenderPass;

struct RenderPassArray {
    RenderPass* first;
};

struct RenderPass {
    char pad0[0x38];
    RenderPass* next;
    char pad1[0x4c - 0x40];
    unsigned char group;
};

enum GEOMETRY_GROUP_ENUM {
    GROUP_INVALID = -1,
    GROUP_9 = 9
};

struct BSBatchRenderer {
    void RegisterPassGeometryGroup(RenderPass* pass, GEOMETRY_GROUP_ENUM group, bool b);
};

struct BSShaderAccumulator {
    char pad0[0xc8];
    BSBatchRenderer BatchRenderer;
    char pad1[0x560 - 0xc8 - 1];
    uint32_t uicurrentPass;

    static bool RegisterObject_OcclusionMap(BSShaderAccumulator* apAccumulator, BSGeometry* apGeometry, BSShaderProperty* apShaderProp);
};

struct BSGeometry {
    virtual void vf0();
    virtual void DeleteThis();
    virtual const unsigned char* GetType();
};

struct BSShaderProperty {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* geometry, uint32_t pass, BSShaderAccumulator* accumulator);
    char pad0[0x30 - 8];
    uint64_t ulFlags;
    char pad1[0x60 - 0x38];
    uint32_t uiLastAccumTime;
};

extern const unsigned char NVFlex_DebrisInstanceGroup_ms_RTTI;
extern const unsigned char BSInstanceGroup_ms_RTTI;
extern uint32_t BSShaderManager_St_uiFrameCount;

RenderPassArray* NVFlex_DebrisInstanceGroup_GetRenderPasses_uint(void* self, uint32_t pass, BSShaderAccumulator* accumulator);
RenderPassArray* BSInstanceGroup_GetRenderPasses(void* self, uint32_t pass, BSShaderAccumulator* accumulator);
void BSBatchRenderer_RegisterPassGeometryGroup(void* self, RenderPass* pass, GEOMETRY_GROUP_ENUM group, bool b);

// src: PC_PDB_2019 0x14282daf0
bool BSShaderAccumulator::RegisterObject_OcclusionMap(
    BSShaderAccumulator* apAccumulator,
    BSGeometry* apGeometry,
    BSShaderProperty* apShaderProp)
{
    const uint64_t flags = apShaderProp->ulFlags;
    if ((flags & 0x4000000ull) > 0)
        return true;
    if ((flags & 0x2ull) > 0)
        return true;
    if ((flags & 0x200000000ull) > 0)
        return true;

    RenderPassArray* passes;
    if (apGeometry && apGeometry->GetType() == &NVFlex_DebrisInstanceGroup_ms_RTTI) {
        passes = NVFlex_DebrisInstanceGroup_GetRenderPasses_uint(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    } else if (apGeometry && apGeometry->GetType() == &BSInstanceGroup_ms_RTTI) {
        passes = BSInstanceGroup_GetRenderPasses(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    } else {
        passes = apShaderProp->GetRenderPasses(apGeometry, apAccumulator->uicurrentPass, apAccumulator);
    }

    if (!passes || !passes->first)
        return true;

    apShaderProp->uiLastAccumTime = BSShaderManager_St_uiFrameCount;

    for (RenderPass* pass = passes->first; pass; pass = pass->next) {
        if (pass->group == 0xb)
            BSBatchRenderer_RegisterPassGeometryGroup(&apAccumulator->BatchRenderer, pass, GROUP_9, false);
        else
            BSBatchRenderer_RegisterPassGeometryGroup(&apAccumulator->BatchRenderer, pass, GROUP_INVALID, false);
    }

    return true;
}
}   // namespace ns_BSShaderAccumulator_RegisterObject_OcclusionMap

// @f4 0x14282dc20  bsshader/BSShaderAccumulator.cpp:1197
void BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(void*);
void BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(void*);

void BSShaderAccumulator_FinishAccumulating_Standard(void* apArg1)
{
    BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(apArg1);
    BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(apArg1);
}

// @f4 0x14282dc50  bsshader/BSShaderAccumulator.cpp:1127
namespace ns_BSShaderAccumulator_FinishAccumulatingPreResolveDepth {
struct BSShaderAccumulator {
    char base[0x560];
    int renderMode;
};

typedef void (*RenderPass)(BSShaderAccumulator*);
extern RenderPass BSShaderAccumulator_pFinishAccumulatingFunc[];

void BSShaderManager_SetRenderMode(int mode);
void BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* accumulator);

void BSShaderAccumulator_FinishAccumulatingPreResolveDepth(BSShaderAccumulator* accumulator) {
    BSShaderManager_SetRenderMode(accumulator->renderMode);
    const int mode = accumulator->renderMode;
    if (mode == 0) {
        BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth(accumulator);
        return;
    }
    const RenderPass pass = BSShaderAccumulator_pFinishAccumulatingFunc[mode];
    if (pass) {
        pass(accumulator);
        return;
    }
    BSShaderAccumulator_pFinishAccumulatingFunc[0](accumulator);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulatingPreResolveDepth

// @f4 0x14282dcb0  bsshader/BSShaderAccumulator.cpp:1179
namespace ns_BSShaderAccumulator_FinishAccumulatingPostResolveDepth {
struct BSShaderAccumulator {
    char pad00[0xc8];
    char member[0x498];  // C8
    int32_t eRenderMode;        // 560
};
void BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator* object);
void BSBatchRenderer_ResetGroupingAlphaGroups(void* member);
void NiAccumulator_FinishAccumulating(BSShaderAccumulator* object);

// Runs BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth in mode 0, else BSBatchRenderer_ResetGroupingAlphaGroups on +0xc8; then NiAccumulator_FinishAccumulating.
void BSShaderAccumulator_FinishAccumulatingPostResolveDepth(BSShaderAccumulator* object)
{
    if (object->eRenderMode == BSShaderManager::BSSM_RENDER_NORMAL) {
        BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth(object);
    } else {
        BSBatchRenderer_ResetGroupingAlphaGroups(object->member);
    }
    NiAccumulator_FinishAccumulating(object);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulatingPostResolveDepth

// @f4 0x14282dd00  bsshader/BSShaderAccumulator.cpp:1207
namespace ns_BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth {
// The per-pass renderer owned by an accumulator.  Only the field the pass
// selection consults is needed here.
struct BSBatchRenderer
{
    uint8_t          pad000[0x318];
    uint32_t         kActivePassIndexListA;  // 0x318: 0xffff when the pass is empty
};

// src: PDB 1.10.155
struct BSShaderAccumulator
{
    uint8_t          pad000[0x10];
    NiCamera*            m_pkCamera;              // 0x10
    uint8_t          pad018[0x39];
    bool             m_bSortByClosestPoint;   // 0x51
    uint8_t          pad052[0x76];
    BSBatchRenderer  BatchRenderer;           // 0xc8

    static void FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* apAccumulator);
};

// src: PDB 1.10.155
struct RendererShadowState
{
    uint32_t         uiDirty;                 // 0x00
    uint8_t          pad004[0xc4];
    uint32_t         eAlphaBlendMode;         // 0xc8
};

extern unsigned __int64 BSGraphics_pDefaultContext;
extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern uint32_t BSShaderManager_St_uiCameraInWaterState;

extern void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator*);
extern void BSShaderAccumulator_RenderOpaqueDecals(BSShaderAccumulator*);
extern void BSShaderAccumulator_RenderBlendedDecals(BSShaderAccumulator*);
extern void BSShaderAccumulator_RenderAllBatches(BSShaderAccumulator*);
extern void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator*, int, bool);
extern void BSShaderAccumulator_RenderAlphaGeometry(BSShaderAccumulator*);
extern void BSBatchRenderer_RenderBatches(BSBatchRenderer*, int, bool, unsigned int);
extern void BSBatchRenderer_EndPass();
extern void BSBatchRenderer_SortAlphaPasses(BSBatchRenderer*, void*, bool);

// Finishes the standard pass when the depth buffer has already been resolved.
void BSShaderAccumulator::FinishAccumulating_Standard_PreResolveDepth(BSShaderAccumulator* apAccumulator) // src: PC_PDB_2019 0x14282dd00
{
    if (apAccumulator->m_pkCamera == nullptr)
        return;

    BSShaderAccumulator_RenderOpaqueDecals(apAccumulator);
    BSShaderAccumulator_RenderAllBatches(apAccumulator);
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 9, false);
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 8, false);
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 0, false);
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 1, false);
    BSShaderManager_SetCurrentAccumulator(apAccumulator);

    BSBatchRenderer* renderer = &apAccumulator->BatchRenderer;
    if (renderer != nullptr && renderer->kActivePassIndexListA != 0xffff)
        BSBatchRenderer_RenderBatches(renderer, 7, false, 0xffffffffu);
    BSBatchRenderer_EndPass();
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 14, false);
    BSShaderAccumulator_RenderBlendedDecals(apAccumulator);

    RendererShadowState* shadow;
    if (BSGraphics_pCurContext != 0)
        shadow = (RendererShadowState*)(BSGraphics_pCurContext + 0x1b70);
    else
        shadow = (RendererShadowState*)(BSGraphics_pDefaultContext + 0x1b70);
    if (shadow->eAlphaBlendMode != BSGraphics::ALPHA_BLEND_MODE_DISABLED)
    {
        shadow->uiDirty |= 0x10u;
        shadow->eAlphaBlendMode = BSGraphics::ALPHA_BLEND_MODE_DISABLED;
    }

    BSBatchRenderer_SortAlphaPasses(renderer, apAccumulator->m_pkCamera, apAccumulator->m_bSortByClosestPoint);
    if (BSShaderManager_St_uiCameraInWaterState == 3)
        BSShaderAccumulator_RenderAlphaGeometry(apAccumulator);

    if (BSGraphics_pCurContext != 0)
        shadow = (RendererShadowState*)(BSGraphics_pCurContext + 0x1b70);
    else
        shadow = (RendererShadowState*)(BSGraphics_pDefaultContext + 0x1b70);
    if (shadow->eAlphaBlendMode != BSGraphics::ALPHA_BLEND_MODE_DISABLED)
    {
        shadow->uiDirty |= 0x10u;
        shadow->eAlphaBlendMode = BSGraphics::ALPHA_BLEND_MODE_DISABLED;
    }
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_Standard_PreResolveDepth

// @f4 0x14282de60  bsshader/BSShaderAccumulator.cpp:1408
namespace ns_BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth {
namespace BSGraphics {
struct RendererShadowState {
  unsigned int uiDirty;
  unsigned char renderBindings[0xa4];
  unsigned int eDepthStencilDepthMode;
  unsigned int eDepthStencilStencilMode;
  unsigned int eDepthStencilExMode;
  unsigned int uiStencilRef;
  unsigned int eRasterStateFillMode;
  unsigned int eRasterStateCullMode;
  unsigned int eRasterStateDepthBiasMode;
  unsigned int eRasterStateScissorMode;
  unsigned int eAlphaBlendMode;
  unsigned int eAlphaBlendAlphaToCoverage;
  unsigned int eAlphaBlendWriteMode;
};

struct Context {
  unsigned char contextData[0x1b70];
  RendererShadowState shadowState;
};

} // namespace BSGraphics
using BSGraphics::Context;
using BSGraphics::RendererShadowState;
extern __declspec(thread) Context *BSGraphics_pCurContext;
extern Context *BSGraphics_pDefaultContext;

inline RendererShadowState &CurrentPassState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState
                       : BSGraphics_pDefaultContext->shadowState;
}

namespace BSGraphics {
enum SetRenderTargetMode { Preserve = 3 };
enum DepthStencilDepthMode { DepthRead = 1, DepthDefault = 3 };
class RenderTargetManager {
public:
  void AcquireRenderTarget(int);
  void ReleaseRenderTarget(int);
  int QCurrentRenderTarget() const;
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
  void SetCurrentViewportDefault();
};
} // namespace BSGraphics
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern int BSShaderManager_St_uiCameraInWaterState;
class ImageSpaceManager {
public:
  static void Copy(int, int);
};
class BSDFPrePassShader {
public:
  static void SetDefaultZMode(BSGraphics::DepthStencilDepthMode);
};
class BSBatchRenderer {
public:
  char batches[0x2e0];
  unsigned kActivePassIndexListA[13][2];
  bool QPassesWithinRange(int, unsigned, unsigned) const;
  void RenderBatches(int, bool, unsigned);
  static void EndPass();
};
class BSShaderAccumulator {
public:
  char accumulatorState[0xc8];
  BSBatchRenderer BatchRenderer;
  void RenderStencilAboveWater();
  void RenderAlphaGeometry();
  void RenderGeometryGroup(unsigned, bool);
  static void
  FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator *);
};
extern void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator *);
static inline void SetWriteMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eAlphaBlendWriteMode != mode) {
    shadowState.uiDirty |= 16;
    shadowState.eAlphaBlendWriteMode = mode;
  }
}
static inline void SetBlendMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eAlphaBlendMode != mode) {
    shadowState.uiDirty |= 16;
    shadowState.eAlphaBlendMode = mode;
  }
}
static inline void SetDepthMode(unsigned mode) {
  RendererShadowState &shadowState = CurrentPassState();
  if (shadowState.eDepthStencilDepthMode != mode) {
    shadowState.uiDirty |= 4;
    shadowState.eDepthStencilDepthMode = mode;
  }
}

// src: PC_PDB_2019 0x14282de60
void BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth(
    BSShaderAccumulator *apAccumulator) {
  bool hasPasses = apAccumulator->BatchRenderer.QPassesWithinRange(10, 0, ~0u);
  if (hasPasses) {
    BSGraphics_gRenderTargetManager.AcquireRenderTarget(13);
    if (BSGraphics_gRenderTargetManager.QCurrentRenderTarget() == 1) {
      ImageSpaceManager::Copy(1, 13);
      BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::Preserve);
      BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::Preserve, 0,
                                                 false);
      BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
    }
    BSShaderManager_SetCurrentAccumulator(apAccumulator);
    BSBatchRenderer *batch = &apAccumulator->BatchRenderer;
    if (batch && batch->kActivePassIndexListA[10][0] != 0xffff)
      batch->RenderBatches(10, false, ~0u);
    BSBatchRenderer::EndPass();
    BSGraphics_gRenderTargetManager.ReleaseRenderTarget(13);
  }
  SetWriteMode(0);
  apAccumulator->RenderGeometryGroup(12, false);
  SetWriteMode(1);
  apAccumulator->RenderGeometryGroup(13, false);
  SetBlendMode(1);
  SetDepthMode(1);
  BSDFPrePassShader::SetDefaultZMode(BSGraphics::DepthRead);
  apAccumulator->RenderGeometryGroup(7, false);
  BSDFPrePassShader::SetDefaultZMode(BSGraphics::DepthDefault);
  SetDepthMode(3);
  SetBlendMode(0);
  if (BSShaderManager_St_uiCameraInWaterState != 3) {
    if (hasPasses)
      apAccumulator->RenderStencilAboveWater();
    apAccumulator->RenderAlphaGeometry();
  }
  SetBlendMode(0);
  apAccumulator->RenderGeometryGroup(18, true);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_Standard_PostResolveDepth

// @f4 0x14282e190  bsshader/BSShaderAccumulator.cpp:2248
namespace ns_BSShaderAccumulator_RenderOpaqueDecals {
namespace BSGraphics
{
    // src: PC_PDB_2019, DepthStencilStateSetDepthMode and AlphaBlendStateSetMode
    enum DepthStencilDepthMode
    {
        kDepthTestAndWrite = 3 // src: reasoned from the opaque decal depth state
    };

    enum AlphaBlendMode
    {
        kBlendDisabled = 0,
        kBlendDecals = 1,
        kBlendOpaqueDecals = 2
    }; // src: reasoned from the opaque decal passes

    struct RendererShadowState // src: PC_PDB_2019, RendererShadowState
    {
        uint32_t stateUpdateFlags; // src: reasoned from the state update bits
        std::aligned_storage<0xa4, 4>::type otherStateBeforeDepthMode;
        DepthStencilDepthMode depthMode;
        std::aligned_storage<0x14, 4>::type otherStateBeforeBlendMode;
        AlphaBlendMode blendMode;
    }; // src: reasoned layout from the state changes

    class Renderer // src: PC_PDB_2019, DepthStencilStateSetDepthMode
    {
    public:
        RendererShadowState& GetShadowState();
        void DepthStencilStateSetDepthMode(DepthStencilDepthMode mode);
        void AlphaBlendStateSetMode(AlphaBlendMode mode);

    private:
        std::aligned_storage<0x1b70, 8>::type rendererData; // src: reasoned from the shadow state placement
        RendererShadowState shadowState;
    };
}

extern BSGraphics::Renderer* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Renderer* BSGraphics_pCurContext;
extern uint8_t BSShaderManager_bUseDepthBias;

inline BSGraphics::RendererShadowState& BSGraphics::Renderer::GetShadowState() // src: reasoned name
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
}

inline void BSGraphics::Renderer::DepthStencilStateSetDepthMode(DepthStencilDepthMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.depthMode != mode)
    {
        state.stateUpdateFlags |= 4;
        state.depthMode = mode;
    }
}

inline void BSGraphics::Renderer::AlphaBlendStateSetMode(AlphaBlendMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.blendMode != mode)
    {
        state.stateUpdateFlags |= 8;
        state.blendMode = mode;
    }
}

// src: PC_PDB_2019, BSShaderAccumulator layout
class BSShaderAccumulator
{
public:
    void RenderOpaqueDecals();
    void RenderGeometryGroup(unsigned int group, bool active); // src: PC_PDB_2019 0x14282f110

private:
    std::aligned_storage<0x58, 8>::type alphaAccumulator;
    unsigned int uiSunPixelCount;
    bool bWaitingForSunQueury;
    float fPercentSunOccludedStored;
    std::aligned_storage<24, 8>::type pSunTests[3];
    bool b1stPerson;
    bool bZPrePass;
    struct NiColorA
    {
        float red, green, blue, alpha;
    } kSilhouetteColor;
    bool bRenderDecals;
};

extern BSGraphics::Renderer* BSGraphics_pDefaultContext;

// src: PC_PDB_2019 0x14282e190
void BSShaderAccumulator::RenderOpaqueDecals()
{
    using namespace BSGraphics;

    if (bRenderDecals)
    {
        BSGraphics_pDefaultContext->DepthStencilStateSetDepthMode(kDepthTestAndWrite);
        BSGraphics_pDefaultContext->AlphaBlendStateSetMode(BSShaderManager_bUseDepthBias ? kBlendOpaqueDecals : kBlendDisabled);
        RenderGeometryGroup(2, false);

        BSGraphics_pDefaultContext->AlphaBlendStateSetMode(BSShaderManager_bUseDepthBias ? kBlendDecals : kBlendDisabled);
        RenderGeometryGroup(3, false);

        BSGraphics_pDefaultContext->DepthStencilStateSetDepthMode(kDepthTestAndWrite);
        BSGraphics_pDefaultContext->AlphaBlendStateSetMode(kBlendDisabled);
    }
}
}   // namespace ns_BSShaderAccumulator_RenderOpaqueDecals

// @f4 0x14282e300  bsshader/BSShaderAccumulator.cpp:2295
namespace ns_BSShaderAccumulator_RenderBlendedDecals {
class BSDFPrePassShader;
class BSShaderAccumulator;
namespace BSGraphics {
enum DepthStencilDepthMode {};
}
class BSDFPrePassShader {
public:
    static void SetDefaultZMode(BSGraphics::DepthStencilDepthMode);
};
class BSShaderAccumulator {
public:
    void RenderBlendedDecals();
    void RenderGeometryGroup(unsigned int, bool);
};

extern char BSShaderManager_bUseDepthBias;
extern int64_t BSGraphics_pDefaultContext;
extern __declspec(thread) int64_t BSGraphics_pCurContext;

// src: PC_PDB_2019 0x14282e300
void BSShaderAccumulator::RenderBlendedDecals()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    int v3;

    if (self[0xc4] != (uint8_t)0x0) {
        v1 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
        if (*(int *)(v1 + 0xa8) != 1) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 4;
            *(uint32_t *)(v1 + 0xa8) = 1;
        }
        BSDFPrePassShader::SetDefaultZMode((BSGraphics::DepthStencilDepthMode)(1));
        v3 = BSShaderManager_bUseDepthBias != '\0';
        v1 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
        if (*(uint32_t *)(v1 + 0xc0) != (uint32_t)v3) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 8;
            *(uint32_t *)(v1 + 0xc0) = (uint32_t)v3;
        }
        ((BSShaderAccumulator *)(self))->RenderGeometryGroup(4, true);
        v1 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
        if (*(int *)(v1 + 0xa8) != 3) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 4;
            *(uint32_t *)(v1 + 0xa8) = 3;
        }
        BSDFPrePassShader::SetDefaultZMode((BSGraphics::DepthStencilDepthMode)(3));
        v1 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
        if (*(int *)(v1 + 0xc0) != 0) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 8;
            *(uint32_t *)(v1 + 0xc0) = 0;
        }
        v1 = (BSGraphics_pCurContext != 0) ? BSGraphics_pCurContext + 0x1b70 : BSGraphics_pDefaultContext + 0x1b70;
        if (*(int *)(v1 + 0xc8) != 0) {
            *(uint32_t *)(v1) = *(uint32_t *)(v1) | 0x10;
            *(uint32_t *)(v1 + 0xc8) = 0;
        }
    }
    return;
}
}   // namespace ns_BSShaderAccumulator_RenderBlendedDecals

// @f4 0x14282e460  bsshader/BSShaderAccumulator.cpp:1614
namespace ns_BSShaderAccumulator_FinishAccumulating_ScreenSplatter {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSShaderAccumulator_RenderAllBatches();

void BSShaderAccumulator_FinishAccumulating_ScreenSplatter(void)
{
    BSShaderAccumulator_RenderAllBatches();
    return;
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_ScreenSplatter

// @f4 0x14282e470  bsshader/BSShaderAccumulator.cpp:1622
namespace ns_BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask {
// BSShaderAccumulator::FinishAccumulating_ShadowMapOrMask
// src: PDB 1.10.155 0x14282e470

struct BSBatchRenderer {
    void RenderBatches(int a1, bool a2, unsigned int a3);
    static void EndPass();

    unsigned char pad00[0x2E8];
    unsigned int unk_2E8;
};

struct BSShaderAccumulator;

extern void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator* accumulator);

class NiCamera;
struct BSShaderAccumulator {
    void RenderGeometryGroup(unsigned int group, bool flag);

    unsigned char pad00[0x10];
    NiCamera* m_pkCamera;
    unsigned char pad18[0xB0];
    BSBatchRenderer renderer;
};

void BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask(BSShaderAccumulator* apAccumulator)
{
    if (!apAccumulator->m_pkCamera)
        return;

    BSShaderManager_SetCurrentAccumulator(apAccumulator);

    BSBatchRenderer* renderer = &apAccumulator->renderer;
    if (renderer) {
        if (renderer->unk_2E8 != 0xFFFF)
            renderer->RenderBatches(1, false, 0xFFFFFFFF);
    }

    BSBatchRenderer::EndPass();
    apAccumulator->RenderGeometryGroup(9, false);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_ShadowMapOrMask

// @f4 0x14282e4e0  bsshader/BSShaderAccumulator.cpp:1767
namespace ns_BSShaderAccumulator_FinishAccumulating_LODOnly {
extern bool BSShaderManager_bLODLandscapeNoise;
struct BSShaderAccumulator {
    char pad00[0x4a0];
    void* child;  // 4A0
};
void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator* object, uint32_t a, uint32_t b);

// When the object has its +0x10 data, runs BSShaderAccumulator_RenderGeometryGroup for 0 and 1 with the flag at 0x1438c50a6 cleared.
void BSShaderAccumulator_FinishAccumulating_LODOnly(BSShaderAccumulator* apAccumulator)
{
    if (*reinterpret_cast<void**>(apAccumulator->pad00 + 0x10)) {
        BSShaderManager_bLODLandscapeNoise = false;
        BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 0, 0);
        BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 1, 0);
        BSShaderManager_bLODLandscapeNoise = true;
    }
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_LODOnly

// @f4 0x14282e530  bsshader/BSShaderAccumulator.cpp:1721
namespace ns_BSShaderAccumulator_FinishAccumulating_VatsMask {
struct FlagObject;
struct Manager;

struct BSShaderAccumulator
{
    uint8_t unk00[0x4a0];
    void* unk4a0;
    void* unk4a8;
};
void BSShaderManager_SetRenderMode(uint32_t);
void BSShaderAccumulator_RenderGeometryGroup(Manager*,uint32_t,uint32_t);
void BSBatchRenderer_GeometryGroup_ClearAndFreePasses(void*,uint32_t);
void BSBatchRenderer_GeometryGroup_Render(FlagObject*,uint32_t);
void BSShaderAccumulator_RenderBatches(Manager*,uint32_t,uint32_t,uint32_t);

void BSShaderAccumulator_FinishAccumulating_VatsMask(BSShaderAccumulator* apAccumulator)
{
    BSShaderManager_SetRenderMode(0x23);
    BSShaderAccumulator_RenderGeometryGroup((Manager*)apAccumulator, 0x10, 0);

    if (apAccumulator->unk4a0)
        BSBatchRenderer_GeometryGroup_ClearAndFreePasses(apAccumulator->unk4a0, 0xd);

    BSShaderManager_SetRenderMode(0x21);

    void* obj = apAccumulator->unk4a8;
    if (obj)
    {
        if ((*(uint8_t*)((uint8_t*)obj + 0x20) & 1) > 0u)
        {
            BSBatchRenderer_GeometryGroup_Render((FlagObject*)obj, 0);
        }
        else
        {
            for (uint32_t i = 0; i < 0xd; ++i)
                BSShaderAccumulator_RenderBatches((Manager*)apAccumulator, i, 0, 0x11);
        }
    }

    void* obj2 = apAccumulator->unk4a8;
    if (obj2)
        BSBatchRenderer_GeometryGroup_ClearAndFreePasses(obj2, 0xd);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_VatsMask

// @f4 0x14282e5f0  bsshader/BSShaderAccumulator.cpp:1738
namespace ns_BSShaderAccumulator_FinishAccumulating_VatsMaskDebug {
struct BSShaderAccumulator {
    uint8_t unk00[0x4a0];
    void* unk4a0;
    void* unk4a8;
};

struct FlagObject {
    uint8_t unk00[0x20];
    uint32_t flags;
};

void BSShaderManager_SetRenderMode(uint32_t index);
void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator* manager, uint32_t count, uint32_t flags);
void BSBatchRenderer_GeometryGroup_ClearAndFreePasses(void* object, uint32_t value);
void BSBatchRenderer_GeometryGroup_Render(FlagObject* object, uint32_t value);
void BSShaderAccumulator_RenderBatches(BSShaderAccumulator* manager, uint32_t index, uint32_t flags, uint32_t count);

void BSShaderAccumulator_FinishAccumulating_VatsMaskDebug(BSShaderAccumulator* apAccumulator)
{
    BSShaderManager_SetRenderMode(0x23);
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 0x10, 0);

    if (apAccumulator->unk4a0)
        BSBatchRenderer_GeometryGroup_ClearAndFreePasses(apAccumulator->unk4a0, 0xd);

    BSShaderManager_SetRenderMode(0x22);

    FlagObject* flagObject = (FlagObject*)apAccumulator->unk4a8;
    if (flagObject)
    {
        if ((flagObject->flags & 1) > 0)
            BSBatchRenderer_GeometryGroup_Render(flagObject, 0);
        else
        {
            for (uint32_t index = 0; index < 0xd; ++index)
                BSShaderAccumulator_RenderBatches(apAccumulator, index, 0, 0x11);
        }
    }

    if (apAccumulator->unk4a8)
        BSBatchRenderer_GeometryGroup_ClearAndFreePasses(apAccumulator->unk4a8, 0xd);
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_VatsMaskDebug

// @f4 0x14282e6b0  bsshader/BSShaderAccumulator.cpp:1755
namespace ns_BSShaderAccumulator_FinishAccumulating_VatsQuery {
struct BSShaderAccumulator {
    char pad00[0x4a0];
    void* child;  // 4A0
};
void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator* object, uint32_t a, uint32_t b);
void BSBatchRenderer_GeometryGroup_ClearAndFreePasses(void* child, uint32_t code);

// Runs BSShaderAccumulator_RenderGeometryGroup(16, 0), then BSBatchRenderer_GeometryGroup_ClearAndFreePasses(13) on the child at +0x4a0.
void BSShaderAccumulator_FinishAccumulating_VatsQuery(BSShaderAccumulator* apAccumulator)
{
    BSShaderAccumulator_RenderGeometryGroup(apAccumulator, 0x10, 0);
    if (apAccumulator->child) {
        BSBatchRenderer_GeometryGroup_ClearAndFreePasses(apAccumulator->child, 0xD);
    }
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_VatsQuery

// @f4 0x14282e6f0  bsshader/BSShaderAccumulator.cpp:1672
namespace ns_BSShaderAccumulator_FinishAccumulating_OcclusionMap {
struct BSBatchRenderer
{
    uint8_t pad000[0x2e8];
    uint32_t idA;               // 0x2e8
    uint8_t pad2ec[0x330 - 0x2ec];
    uint32_t idB;               // 0x330
};

struct BSShaderAccumulator
{
    uint8_t pad00[0x10];
    NiCamera* m_pkCamera;               // 0x10
    uint8_t pad18[0xc8 - 0x18];
    BSBatchRenderer BatchRenderer;          // 0xc8

    void BSShaderAccumulator_FinishAccumulating_OcclusionMap();
};

void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator* self);
void BSBatchRenderer_RenderBatches(BSBatchRenderer* sub, uint32_t a, uint32_t b, uint32_t c);
void BSBatchRenderer_EndPass();
void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator* self, uint32_t a, uint32_t b);

void BSShaderAccumulator::BSShaderAccumulator_FinishAccumulating_OcclusionMap()
{
    if (m_pkCamera)
    {
        BSShaderManager_SetCurrentAccumulator(this);
        BSBatchRenderer* p = &BatchRenderer;
        if (p && p->idA != 0xffff)
            BSBatchRenderer_RenderBatches(p, 1, 0, 0xffffffffu);
        BSBatchRenderer_EndPass();
        BSShaderManager_SetCurrentAccumulator(this);
        if (p && p->idB != 0xffff)
            BSBatchRenderer_RenderBatches(p, 10, 0, 0xffffffffu);
        BSBatchRenderer_EndPass();
        BSShaderAccumulator_RenderGeometryGroup(this, 9, 0);
    }
}
}   // namespace ns_BSShaderAccumulator_FinishAccumulating_OcclusionMap

// @f4 0x14282e790  bsshader/BSShaderAccumulator.cpp:1973
// Does nothing (an empty override or callback).
void BSShaderAccumulator_ClearDebugStats()
{
}

// @f4 0x14282e7a0  bsshader/BSShaderAccumulator.cpp:1980
namespace ns_BSShaderAccumulator_ClearRenderPasses {
struct Node {
    Node* next;
    uint64_t unk08;
    void* unk10;
};

struct BSShaderAccumulator {
    uint8_t unk00[0x18];
    Node* m_kItems_m_pkHead;
    void* m_kItems_m_pkTail;
    uint32_t m_kItems_m_kAllocator;
    void ClearRenderPasses();
};

extern "C" void BSPointerAllocator_Deallocate(void* container, void* node);

void BSShaderAccumulator::ClearRenderPasses()
{
    Node* next = m_kItems_m_pkHead;
    while (next)
    {
        Node* node = next;
        next = next->next;
        node->unk10 = 0;
        BSPointerAllocator_Deallocate(&m_kItems_m_kAllocator, node);
    }
    m_kItems_m_kAllocator = 0;
    m_kItems_m_pkHead = 0;
    m_kItems_m_pkTail = 0;
}
}   // namespace ns_BSShaderAccumulator_ClearRenderPasses

// @f4 0x14282e800  bsshader/BSShaderAccumulator.cpp:2374
namespace ns_BSShaderAccumulator_GetRefractivePassCount {
struct Inner {
    char pad00[0x1c];
    uint32_t value;  // 1C
};
struct BSShaderAccumulator {
    char pad00[0x448];
    Inner* inner;  // 448
    uint32_t GetRefractivePassCount();
};

// Returns the value at +0x1c of the object at +0x448.
uint32_t BSShaderAccumulator::GetRefractivePassCount()
{
    return inner->value;
}
}   // namespace ns_BSShaderAccumulator_GetRefractivePassCount

// @f4 0x14282e820  bsshader/BSShaderAccumulator.cpp:1877
namespace ns_BSShaderAccumulator_RenderNormals {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern char BSGraphics_gState;
extern char BSGraphics_gRenderer;
extern bool ImageSpaceEffectRefraction_bClearedNormalsTexture;
extern bool ImageSpaceEffectRefraction_bActive;

class NiCamera;
class BSShaderAccumulator;

extern NiColorA clr5500;
extern unsigned int S19_BSShaderAccumulator;

struct GeometryGroupList {
    unsigned char listData[0x1c];
    int count;
};

struct GeometryGroupSet {
    unsigned char setData[0x1c];
    unsigned int count;
};

extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(void *self);
extern void BSGraphics_State_SetCameraData(void *self, class NiCamera const * apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
extern void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator *self, unsigned int auiGeometryGroup, bool abAlphaPass);
extern void BSBatchRenderer_GeometryGroup_ClearPasses(void *self, int aiShader);
extern void BSGraphics_Renderer_SetClearColor(void *self, float r, float g, float b, float a);
extern void BSGraphics_Renderer_Flush(void *self);
extern void BSShaderManager_SetCurrentAccumulator(class BSShaderAccumulator * apAccum);
extern void BSGraphics_Renderer_RestorePreviousClearColor(void *self);

class BSShaderAccumulator {
public:
    unsigned char accumulatorHeader[0x10];
    NiCamera* camera;
    unsigned char accumulatorData[0x448 - 0x18];
    GeometryGroupSet* pGeometryGroups;
    GeometryGroupList* pBatchRenderer;

    bool RenderNormals(NiCamera* ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar);
};

// src: PC_PDB_2019 0x14282e820
bool BSShaderAccumulator::RenderNormals(NiCamera* ap1stPersonCamera, float af1stPersonNear, float af1stPersonFar, float afNear, float afFar)
{
    if ((S19_BSShaderAccumulator & 1) == 0) {
        S19_BSShaderAccumulator |= 1;
        clr5500.r = 0.5f;
        clr5500.g = 0.5f;
        clr5500.b = 0.0f;
        clr5500.a = 0.0f;
    }
    bool bSetClearColor = false;
    bool bRenderedFirstPerson = false;
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 2) {
            state.dirty |= 16;
            state.writeMode = 2;
        }
    }
    if (ImageSpaceEffectRefraction_bClearedNormalsTexture && pBatchRenderer->count > 0) {
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 14, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSGraphics_State_SetCameraData(&BSGraphics_gState, ap1stPersonCamera, false, af1stPersonNear, af1stPersonFar);
        BSShaderAccumulator_RenderGeometryGroup(this, 6, false);
        bRenderedFirstPerson = true;
    }
    BSBatchRenderer_GeometryGroup_ClearPasses(pBatchRenderer, 13);
    if (pGeometryGroups->count > 0) {
        ImageSpaceEffectRefraction_bActive = true;
        if (!bRenderedFirstPerson) {
            if (!ImageSpaceEffectRefraction_bClearedNormalsTexture) {
                BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.5f, 0.5f, 0.0f, 0.0f);
                bSetClearColor = true;
            }
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 14, ImageSpaceEffectRefraction_bClearedNormalsTexture ? 3 : 0);
            BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
            BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
            ImageSpaceEffectRefraction_bClearedNormalsTexture = true;
            BSGraphics_State_SetCameraData(&BSGraphics_gState, camera, false, afNear, afFar);
        }
        BSShaderManager_SetCurrentAccumulator(this);
        BSShaderAccumulator_RenderGeometryGroup(this, 5, false);
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (bSetClearColor)
        BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
    return false;
}
}   // namespace ns_BSShaderAccumulator_RenderNormals

// @f4 0x14282ead0  bsshader/BSShaderAccumulator.cpp:2382
namespace ns_BSShaderAccumulator_ClearGroupPasses {
struct BSShaderAccumulator {
    char pad000[0x420];
    void* slots[1];    // 420
    void BSShaderAccumulator_ClearGroupPasses(int32_t index, bool on);
};

void BSBatchRenderer_GeometryGroup_ClearAndFreePasses(void* slot, uint32_t id);
void BSBatchRenderer_GeometryGroup_ClearPasses(void* slot, uint32_t id);

void BSShaderAccumulator::BSShaderAccumulator_ClearGroupPasses(int32_t aeGroup, bool abFreePasses)
{
    void* s = slots[aeGroup];
    if (s) {
        if (abFreePasses)
            BSBatchRenderer_GeometryGroup_ClearAndFreePasses(s, 0xd);
        else
            BSBatchRenderer_GeometryGroup_ClearPasses(s, 0xd);
    }
}
}   // namespace ns_BSShaderAccumulator_ClearGroupPasses

// @f4 0x14282eb00  bsshader/BSShaderAccumulator.cpp:2027
namespace ns_BSShaderAccumulator_StartGroupingAlphas {
class NiCamera;
struct BSShaderAccumulator {
    char pad00[0x10];
    NiCamera* m_pkCamera;   // 10
    char pad18[0x39];
    bool m_bSortByClosestPoint;      // 51
    char pad52[0x76];
    char member[1]; // C8
};
void* BSBatchRenderer_StartGroupingAlphas(void* member, void* a, void* b, void* source, bool flag);

// Calls BSBatchRenderer_StartGroupingAlphas on the member at +0xc8 with the source (+0x10) and flag (+0x51).
void* BSShaderAccumulator_StartGroupingAlphas(BSShaderAccumulator* object, void* aBound, void* abZPrePass)
{
    return BSBatchRenderer_StartGroupingAlphas(object->member, aBound, abZPrePass, object->m_pkCamera, object->m_bSortByClosestPoint);
}
}   // namespace ns_BSShaderAccumulator_StartGroupingAlphas

// @f4 0x14282eb30  bsshader/BSShaderAccumulator.cpp:2032
namespace ns_BSShaderAccumulator_StopGroupingAlphas {
struct BSShaderAccumulator;

struct BSShaderAccumulator
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void BSBatchRenderer_StopGroupingAlphas(void*);

void BSShaderAccumulator_StopGroupingAlphas(BSShaderAccumulator* apArg1)
{
    BSBatchRenderer_StopGroupingAlphas(&apArg1->mc8);
}
}   // namespace ns_BSShaderAccumulator_StopGroupingAlphas

// @f4 0x14282eb50  bsshader/BSShaderAccumulator.cpp:2036
namespace ns_BSShaderAccumulator_IsGroupingAlphas {
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;

bool BSShaderAccumulator_IsGroupingAlphas()
{
    return BSBatchRenderer_iGroupingAlphas > 0;
}
}   // namespace ns_BSShaderAccumulator_IsGroupingAlphas

// @f4 0x14282eb80  bsshader/BSShaderAccumulator.cpp:2040
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;  // a per-thread flag in .tls (offset 0x1560)

// Returns this thread's flag at .tls offset 0x1560.
bool BSShaderAccumulator_IsAlphaGroupZPrePass()
{
    return BSBatchRenderer_bAlphaGroupZPrePass;
}

// @f4 0x14282ed50  bsshader/BSShaderAccumulator.cpp:2091
namespace ns_BSShaderAccumulator_ResetSunOcclusion {
// One tracked metric source.  src: reasoned from the field layout and the writer at 0x14282f240.
struct SunOcclusionTest {
    void* pOcclusionQuery;     // +0x00: object the value is sampled from
    float fPercentOccluded;      // +0x08: last sampled value
    uint32_t uiPixelCount;   // +0x0c: sample count
    uint32_t uiFrameCount; // +0x10: number of failed refreshes
    uint8_t bWaiting;  // +0x14: needs a refresh
};

// Aggregates the per-source metrics into the object's summary fields.
struct BSShaderAccumulator {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    uint32_t uiSunPixelCount;    // +0x58
    uint8_t bWaitingForSunQueury;        // +0x5c
    float fPercentSunOccludedStored;       // +0x60
    SunOcclusionTest slots[3];  // +0x68
    void ResetSunOcclusion();
};

void BSShaderAccumulator_EvaluateSunOcclusionResults(BSShaderAccumulator* self, uint32_t index);

void BSShaderAccumulator::ResetSunOcclusion()
{
    uint32_t minCount = 0x7fffffff;
    float maxValue = 0.0f;
    bool allClear = true;

    for (int i = 0; i < 3; ++i) {
        SunOcclusionTest& slot = slots[i];
        if (slot.bWaiting) {
            BSShaderAccumulator_EvaluateSunOcclusionResults(this, i);
            if (slot.bWaiting) {
                ++slot.uiFrameCount;
                bWaitingForSunQueury = 1;
                allClear = false;
            }
        }
        float value = slot.fPercentOccluded;
        if (value > 0.0f || slot.uiPixelCount > 0u) {
            if (slot.uiPixelCount < minCount) {
                minCount = slot.uiPixelCount;
            }
            if (value > maxValue) {
                maxValue = value;
            }
        }
    }

    if (allClear) {
        fPercentSunOccludedStored = maxValue;
        bWaitingForSunQueury = 0;
        if (minCount < 10u) {
            fPercentSunOccludedStored = 1.0f;
        }
        uiSunPixelCount = minCount;
        for (int i = 0; i < 3; ++i) {
            slots[i].fPercentOccluded = 0.0f;
            slots[i].uiPixelCount = 0;
        }
    }
}
}   // namespace ns_BSShaderAccumulator_ResetSunOcclusion

// @f4 0x14282ee40  bsshader/BSShaderAccumulator.cpp:2168
namespace ns_BSShaderAccumulator_ClearSunQueries {
extern int BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyOcclusionQuery(void* manager, void* handle);


struct BSShaderAccumulator {
    uint8_t unk00[0x68];
    SunOcclusionTest slots[3];
    void ClearSunQueries();
};

void BSShaderAccumulator::ClearSunQueries()
{
    for (int i = 0; i < 3; ++i)
    {
        SunOcclusionTest* slot = &slots[i];
        if (slot->pOcclusionQuery != 0)
        {
            BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, slot->pOcclusionQuery);
            slot->pOcclusionQuery = 0;
            slot->bWaiting = 0;
        }
    }
    unk00[0x5c] = 0;
}
}   // namespace ns_BSShaderAccumulator_ClearSunQueries

// @f4 0x14282eeb0  bsshader/BSShaderAccumulator.cpp:2184
namespace ns_BSShaderAccumulator_ClearBloodSplatter {
struct BSShaderAccumulator {
    char pad00[0xc8];
    char member[1];  // C8
    void ClearBloodSplatter();
};
void BSBatchRenderer_ClearRenderPasses(void* member, void* a, void* b, void* c);

// Calls BSBatchRenderer_ClearRenderPasses on the member at +0xc8 with kind 9.
void BSShaderAccumulator::ClearBloodSplatter()
{
    BSBatchRenderer_ClearRenderPasses(member, reinterpret_cast<void*>(9), 0, 0);
}
}   // namespace ns_BSShaderAccumulator_ClearBloodSplatter

// @f4 0x14282eed0  bsshader/BSShaderAccumulator.cpp:2189
namespace ns_BSShaderAccumulator_ClearEffectPasses {
struct BSShaderAccumulator {
    char pad00[0xc8];
    char member[1];  // C8
    void ClearEffectPasses();
};
void BSBatchRenderer_ClearRenderPasses(void* member, void* a, void* b, void* c);

// Calls BSBatchRenderer_ClearRenderPasses on the member at +0xc8 with three null arguments.
void BSShaderAccumulator::ClearEffectPasses()
{
    BSBatchRenderer_ClearRenderPasses(member, 0, 0, 0);
}
}   // namespace ns_BSShaderAccumulator_ClearEffectPasses

// @f4 0x14282eef0  bsshader/BSShaderAccumulator.cpp:2194
namespace ns_BSShaderAccumulator_RenderAllBatches {
struct BatchPass
{
    uint32_t firstGroup;
    uint32_t unk04;
};

// src: PC_PDB_2019 0x14287f380
class BSBatchRenderer
{
public:
    void RenderBatches(int pass, bool alphaTest, unsigned int groupMask);  // src: PC_PDB_2019 0x14287f380
    static void EndPass();  // src: PC_PDB_2019 0x14287fbb0

    uint8_t pad000[0x2E0];
    BatchPass passes[13];
    uint8_t pad348[0x480 - 0x348];
};

// src: RTTI
class BSShaderAccumulator;

void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator* accumulator);

// src: RTTI
class BSShaderAccumulator
{
public:
    void RenderAllBatches();

    uint8_t pad000[0xC8];
    BSBatchRenderer BatchRenderer;
};

// src: PC_PDB_2019 0x14282eef0
void BSShaderAccumulator::RenderAllBatches()
{
    for (unsigned int pass = 0; pass < 13; ++pass)
    {
        BSShaderManager_SetCurrentAccumulator(this);
        BSBatchRenderer* renderer = &BatchRenderer;
        if (renderer && renderer->passes[pass].firstGroup != 0xFFFF)
        {
            renderer->RenderBatches(pass, false, 0xFFFFFFFF);
        }
        BSBatchRenderer::EndPass();
    }
}
}   // namespace ns_BSShaderAccumulator_RenderAllBatches

// @f4 0x14282ef70  bsshader/BSShaderAccumulator.cpp:2202
namespace ns_BSShaderAccumulator_RenderBatches {
struct PassSlot {
    uint32_t id;
    uint32_t unk04;
};

struct BSBatchRenderer {
    uint8_t unk00[0x2e0];
    PassSlot slots[0xe];
    bool bAutoClearPasses;
};

struct GeometryGroup {
    BSBatchRenderer* data;
};

struct BSShaderAccumulator;
void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator* renderer);
void BSBatchRenderer_RenderBatches(BSBatchRenderer* data, uint32_t index, bool flag, int32_t slot);
void BSBatchRenderer_GeometryGroup_ClearPasses(GeometryGroup* holder, uint32_t index);
void BSBatchRenderer_EndPass();

struct BSShaderAccumulator {
    void BSShaderAccumulator_RenderBatches(uint32_t index, bool flag, int32_t slot);

    uint8_t unk00[0xc8];
    BSBatchRenderer BatchRenderer;
    uint8_t unk_pad[0x420 - 0xc8 - sizeof(BSBatchRenderer)];
    GeometryGroup* holders[8];
};

// Runs a render pass on the default or slot data, then flushes.
void BSShaderAccumulator::BSShaderAccumulator_RenderBatches(uint32_t aiShader, bool abAlphaPass, int32_t aeGroup) {
    BSShaderManager_SetCurrentAccumulator(this);
    GeometryGroup* holder = 0;
    BSBatchRenderer* data = &BatchRenderer;
    if (aeGroup > -1) {
        holder = holders[aeGroup];
        data = holder->data;
    }
    if (data && data->slots[aiShader].id != 0xffff) {
        BSBatchRenderer_RenderBatches(data, aiShader, abAlphaPass, aeGroup);
    }
    if (holder && data && data->bAutoClearPasses) {
        BSBatchRenderer_GeometryGroup_ClearPasses(holder, aiShader);
    }
    BSBatchRenderer_EndPass();
}
}   // namespace ns_BSShaderAccumulator_RenderBatches

// @f4 0x14282f020  bsshader/BSShaderAccumulator.cpp:2229
namespace ns_BSShaderAccumulator_RenderBatchesInOrder {
// src: PC_PDB_2019 (BSBatchRenderer)
class BSBatchRenderer {
public:
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    static void EndPass();

    uint8_t m_pad000[0x2e0];

    struct Entry {
        uint32_t m_uiFirst;    // +0x00
        uint32_t m_uiSecond;   // +0x04
    };
    Entry m_entries[1];        // +0x2e0
};

// src: PC_PDB_2019 (NiAlphaAccumulator)
class NiAlphaAccumulator {
public:
    virtual void Unk00();
    uint8_t m_pad008[0xc0];   // to +0xc8
};

// src: PC_PDB_2019 0x14282f020 (BSShaderAccumulator)
class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);

    BSBatchRenderer BatchRenderer;   // +0xc8
};

// Remembers the active accumulator.  src: traced callee 0x1427d7000
extern "C" void BSShaderManager_SetCurrentAccumulator(void* apAccumulator);

// Renders the shader's batches for one pass and ends the pass.
//
// The unsigned cast on the index is load-bearing: with a plain `int` index cl
// sign-extends it (`movsxd rdi,edx`), while the game zero-extends
// (`mov edi,edx`) — so the array element is reached with an unsigned index.
// The pointer local keeps cl's `test rcx,rcx` null check on the batch renderer.
void BSShaderAccumulator::RenderBatchesInOrder(int aiShader, bool abAlphaPass)
{
    BSShaderManager_SetCurrentAccumulator(this);

    BSBatchRenderer* pRenderer = &BatchRenderer;
    if (pRenderer && pRenderer->m_entries[(unsigned int)aiShader].m_uiFirst != 0xffff)
        pRenderer->RenderBatchesInOrder(aiShader, abAlphaPass);

    BSBatchRenderer::EndPass();
}
}   // namespace ns_BSShaderAccumulator_RenderBatchesInOrder

// @f4 0x14282f080  bsshader/BSShaderAccumulator.cpp:2003
namespace ns_BSShaderAccumulator_ClearActivePasses {
struct SlotRange {
    uint32_t first;
    uint32_t last;
};

struct Cache;
void BSBatchRenderer_ClearPassGroups(Cache* cache);

struct Channel;
void BSBatchRenderer_GeometryGroup_ClearPasses(Channel* channel, uint32_t flags);

struct BSShaderAccumulator {
    void BSShaderAccumulator_ClearActivePasses(bool force);

    uint8_t unk000[0xc8];
    uint8_t cache[0x2e0];
    SlotRange ranges[13];
    uint64_t unk410;
    bool BatchRenderer_bAutoClearPasses;
    uint8_t unk419[7];
    Channel* channels[23];
};

// Resets the slot ranges (when dirty or forced), clears the cache and flushes every channel.
void BSShaderAccumulator::BSShaderAccumulator_ClearActivePasses(bool abForce) {
    if (abForce || BatchRenderer_bAutoClearPasses) {
        for (int i = 0; i < 13; ++i) {
            ranges[i].last = 0xffff;
            ranges[i].first = 0xffff;
        }
    }
    BSBatchRenderer_ClearPassGroups(reinterpret_cast<Cache*>(cache));
    for (int i = 0; i < 23; ++i) {
        if (channels[i]) {
            BSBatchRenderer_GeometryGroup_ClearPasses(channels[i], 0xd);
        }
    }
}
}   // namespace ns_BSShaderAccumulator_ClearActivePasses

// @f4 0x14282f110  bsshader/BSShaderAccumulator.cpp:2337
namespace ns_BSShaderAccumulator_RenderGeometryGroup {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSBatchRenderer
{
class GeometryGroup
{
public:
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    void Render(bool flag);
};
}

class BSShaderAccumulator
{
public:
    uint8_t unknown000[0x420];
    BSBatchRenderer::GeometryGroup* groups[13];
    void RenderBatches(int pass, bool flag, int index);
public:
    void RenderGeometryGroup(unsigned int groupIndex, bool flag);
};

void BSShaderAccumulator::RenderGeometryGroup(unsigned int auiGeometryGroup, bool abAlphaPass)
{
    int index = static_cast<int>(auiGeometryGroup);
    BSBatchRenderer::GeometryGroup* group = groups[index];
    if (group)
    {
        if ((group->unknown020 & 1u) > 0u)
        {
            group->Render(abAlphaPass);
        }
        else
        {
            for (uint32_t pass = 0; pass < 13; ++pass)
                RenderBatches(static_cast<int>(pass), abAlphaPass, index);
        }
    }
}
}   // namespace ns_BSShaderAccumulator_RenderGeometryGroup

// @f4 0x14282f1a0  bsshader/BSShaderAccumulator.cpp:2356
namespace ns_BSShaderAccumulator_SortAlphaPasses {
class NiCamera;
struct BSShaderAccumulator {
    char pad00[0x10];
    NiCamera* m_pkCamera;   // 10
    char pad18[0x39];
    bool m_bSortByClosestPoint;      // 51
    char pad52[0x76];
    char member[1]; // C8
    void SortAlphaPasses();
};
void BSBatchRenderer_SortAlphaPasses(void* member, void* source, bool flag);

// Calls BSBatchRenderer_SortAlphaPasses on the member at +0xc8 with the source (+0x10) and the flag (+0x51).
void BSShaderAccumulator::SortAlphaPasses()
{
    BSBatchRenderer_SortAlphaPasses(member, m_pkCamera, m_bSortByClosestPoint);
}
}   // namespace ns_BSShaderAccumulator_SortAlphaPasses

// @f4 0x14282f1c0  bsshader/BSShaderAccumulator.cpp:2362
namespace ns_BSShaderAccumulator_QPassesWithinRange {
struct BSShaderAccumulator;

struct BSShaderAccumulator
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
    void QPassesWithinRange();
};

void BSBatchRenderer_QPassesWithinRange(void*);

void BSShaderAccumulator::QPassesWithinRange()
{
    BSBatchRenderer_QPassesWithinRange(&mc8);
}
}   // namespace ns_BSShaderAccumulator_QPassesWithinRange

// @f4 0x14282f1e0  bsshader/BSShaderAccumulator.cpp:2367
namespace ns_BSShaderAccumulator_GetPassesInGroup {
struct GeometryGroup {
    char pad00[0x1c];
    int32_t count;  // 1C
};
struct BSShaderAccumulator {
    char pad00[0x420];
    GeometryGroup* entries[1];  // 420
    bool GetPassesInGroup(int32_t index);
};

// True when entry index (+0x420) has a positive count.
bool BSShaderAccumulator::GetPassesInGroup(int32_t aiGroup)
{
    return entries[aiGroup]->count > 0;
}
}   // namespace ns_BSShaderAccumulator_GetPassesInGroup

// @f4 0x14282f200  bsshader/BSShaderAccumulator.cpp:2393
namespace ns_BSShaderAccumulator_SetShadowLight {
class BSLight {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct BSShaderAccumulator {
    char pad00[0x568];
    BSLight* spShadowLight;  // 568
    void SetShadowLight(BSLight* object);
};

// Sets the reference-counted object at +0x568.
void BSShaderAccumulator::SetShadowLight(BSLight* apLight)
{
    BSLight* old = spShadowLight;
    if (old != apLight) {
        if (apLight) {
            _InterlockedIncrement(&apLight->refCount);
        }
        spShadowLight = apLight;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_BSShaderAccumulator_SetShadowLight

// @f4 0x14282f240  bsshader/BSShaderAccumulator.cpp:2142
namespace ns_BSShaderAccumulator_EvaluateSunOcclusionResults {
// BSShaderAccumulator_EvaluateSunOcclusionResults: polls one of three pending requests; when it finishes, stores the
// result code and a weight that falls with the code (1.0 for a zero code).

extern char BSGraphics_gRenderer;
extern const float real_3f800000;
extern const float real_3a2ec33e;

int32_t BSGraphics_Renderer_GetOcclusionQueryResults(void* manager, void* handle, uint32_t flags, bool wait);

struct SunOcclusionTest
{
	void* pOcclusionQuery;
	float fPercentOccluded;
	uint32_t uiPixelCount;
	uint32_t uiFrameCount;
	bool bWaiting;
};

struct BSShaderAccumulator
{
	uint8_t pad00[0x68];
	SunOcclusionTest requests[3];

	void BSShaderAccumulator_EvaluateSunOcclusionResults(uint32_t a_index);
};

void BSShaderAccumulator::BSShaderAccumulator_EvaluateSunOcclusionResults(uint32_t aiTestNumber)
{
	if (aiTestNumber < 3) {
		SunOcclusionTest& request = requests[aiTestNumber];
		if (request.bWaiting && request.pOcclusionQuery) {
			uint32_t code = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, request.pOcclusionQuery, 0, true);
			if (code != (uint32_t)-1) {
				if (code == 0)
					request.fPercentOccluded = 1.0f;
				else
					request.fPercentOccluded = real_3f800000 - (float)(code > 1500 ? 1500 : code) * real_3a2ec33e;
				request.uiPixelCount = code;
				request.bWaiting = false;
			}
		}
	}
}
}   // namespace ns_BSShaderAccumulator_EvaluateSunOcclusionResults

// @f4 0x14282f2e0  bsshader/BSShaderAccumulator.cpp:1822
namespace ns_BSShaderAccumulator_RenderAlphaGeometry {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

class BSBatchRenderer
{
public:
    static void __cdecl EndPass();
    void SortGroupingAlphaGroups();
    float GetNextAlphaDepth(const NiPoint3& arCameraPos, float afBias);
    void RenderNextAlpha(const NiPoint3& arCameraPos, float afBias, float afDepth);
    void ClearAlphaLists();
};

namespace BSGraphics
{
    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED,
        DEPTH_STENCIL_DEPTH_MODE_TEST,
        DEPTH_STENCIL_DEPTH_MODE_WRITE,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE
    };

    // The renderer's pending pipeline state; changes are marked dirty and applied before the next draw.
    class RendererShadowState
    {
    public:
        void SetDepthStencilDepthMode(DepthStencilDepthMode aeMode)
        {
            DepthStencilDepthMode& eCurrent = *reinterpret_cast<DepthStencilDepthMode*>(reinterpret_cast<char*>(this) + 0xbc);
            if (eCurrent != aeMode)
            {
                uiStateUpdateFlags |= 8;
                eCurrent = aeMode;
            }
        }

        void SetDepthStencilStencilMode(unsigned int auiMode)
        {
            unsigned int& uiCurrent = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0xc8);
            if (uiCurrent != auiMode)
            {
                uiStateUpdateFlags |= 0x10;
                uiCurrent = auiMode;
            }
        }

        unsigned int uiStateUpdateFlags;
    };

    // The renderer context of a thread; its shadow state sits inside it.
    class RendererContext
    {
    public:
        RendererShadowState* GetShadowState() { return reinterpret_cast<RendererShadowState*>(reinterpret_cast<char*>(this) + 0x1b70); }
    };
}

extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;   // the calling thread's renderer context
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;                      // the main renderer context

inline BSGraphics::RendererShadowState* GetRendererShadowState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->GetShadowState() : BSGraphics_pDefaultContext->GetShadowState();
}

class BSShaderAccumulator
{
public:
    void RenderAlphaGeometry();
};

// src: PC_PDB_2019 0x14282f2e0
void BSShaderAccumulator::RenderAlphaGeometry()
{
    BSBatchRenderer::EndPass();
    GetRendererShadowState()->SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST);

    char* pThis = reinterpret_cast<char*>(this);
    BSBatchRenderer* pBatchRenderer = reinterpret_cast<BSBatchRenderer*>(pThis + 0xc8);
    pBatchRenderer->SortGroupingAlphaGroups();

    {
        // Draw the sorted alpha geometry back to front from the camera.
        const char* pCamera = *reinterpret_cast<char**>(pThis + 0x10);
        NiPoint3 cameraDir = *reinterpret_cast<const NiPoint3*>(pCamera + 0x70);
        float fBias = *(pThis + 0x51) ? 1.0f : 0.0f;

        float fDepth = pBatchRenderer->GetNextAlphaDepth(cameraDir, fBias);
        while (fDepth > -FLT_MAX)
        {
            pBatchRenderer->RenderNextAlpha(cameraDir, fBias, fDepth);
            fDepth = pBatchRenderer->GetNextAlphaDepth(cameraDir, fBias);
        }
    }
    pBatchRenderer->ClearAlphaLists();

    GetRendererShadowState()->SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST);
    GetRendererShadowState()->SetDepthStencilStencilMode(0);
    BSBatchRenderer::EndPass();
}
}   // namespace ns_BSShaderAccumulator_RenderAlphaGeometry

// @f4 0x14282f550  bsshader/BSShaderAccumulator.cpp:1017
class Obj
{
public:
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* V59();
};

bool GetGeometryHasSegmentData(Obj* p)
{
    return p ? p->V59() != 0 : false;
}

// @f4 0x14282f580  bsshader/BSShaderAccumulator.cpp:1361
namespace ns_RenderDebugGeo_Recursive {
extern uint32_t BSShaderManager_St_uiFrameCount;
extern uint64_t BSGraphics_pDefaultContext;

struct BSShaderAccumulator {
    uint8_t unk00[0x560];
    uint32_t eRenderMode;
};


struct Wrapper {
    BSRenderPass* pass;
};

struct Extra {
    uint8_t unk00[0x28];
    uint8_t flag28;
};

struct RenderState {
    uint32_t flags;
    uint8_t unk04[0xa4];
    uint32_t mode;
};

struct Renderer {
    uint8_t unk00[0x1b70];
    RenderState state;
};

__declspec(thread) uint8_t DAT_pad[0xb20];
extern __declspec(thread) Renderer* BSGraphics_pCurContext;

static inline RenderState* GetState(Renderer* renderer)
{
    if (renderer)
        return &renderer->state;
    return &((Renderer*)BSGraphics_pDefaultContext)->state;
}

struct Geo {
    uint8_t unk00[0x130];
    Extra* extra130;
    bool HasExtraFlag() const { return extra130 ? (bool)(extra130->flag28 & 1) : false; }
    void* source138;
};

struct Node;

struct NiAVObject {
    virtual void unk00() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void unk18() {}
    virtual Node* unk20() = 0;
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual Geo* IsGeometry() = 0;
};

struct Node : NiAVObject {
    uint8_t nodePad08[0x100];
    uint8_t flag108;
    uint8_t nodePad109[0x1f];
    Node** children128;
    uint16_t nodePad130;
    uint16_t count132;
};

struct BSEffectShaderProperty {
    virtual void unk00() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void Type() {}
    virtual void Update() {}
    virtual void SetupGeometry() {}
    virtual Wrapper* GetRenderPasses(Geo* geo, uint32_t flags, BSShaderAccumulator* accumulator) = 0;

    uint8_t srcPad08[0x28];
    uint64_t ulFlags;
    uint8_t srcPad38[0x28];
    uint32_t uiLastAccumTime;
};

bool BSBatchRenderer_RenderPassImmediately(BSRenderPass* pass, uint32_t flags, bool extraFlag);

// src: PC_PDB_2019 0x14282f580
void RenderDebugGeo_Recursive(NiAVObject* apObj, BSShaderAccumulator* apAccumulator)
{
    Geo* geo = apObj->IsGeometry();
    if (geo)
    {
        BSEffectShaderProperty* source = (BSEffectShaderProperty*)geo->source138;
        uint32_t passFlags = apAccumulator->eRenderMode;
        Wrapper* wrapper = source->GetRenderPasses(geo, passFlags, apAccumulator);
        source->uiLastAccumTime = BSShaderManager_St_uiFrameCount;
        if (wrapper)
        {
            uint64_t flags = source->ulFlags;
            if ((flags & 0x80000000) > 0)
            {
                if ((flags & 0x100000000) > 0)
                {
                    RenderState* state = GetState(BSGraphics_pCurContext);
                    if (state->mode != 3)
                    {
                        state->mode = 3;
                        state->flags |= 4;
                    }
                }
                else
                {
                    RenderState* state = GetState(BSGraphics_pCurContext);
                    if (state->mode != 1)
                    {
                        state->mode = 1;
                        state->flags |= 4;
                    }
                }
            }
            else
            {
                RenderState* state = GetState(BSGraphics_pCurContext);
                if (state->mode != 0)
                {
                    (&state->mode)[0] = 0;
                    state->flags |= 4;
                }
            }

            BSBatchRenderer_RenderPassImmediately(wrapper->pass, wrapper->pass->uiPassEnum, geo->HasExtraFlag());

            RenderState* state = GetState(BSGraphics_pCurContext);
            if (state->mode != 3)
            {
                state->flags |= 4;
                state->mode = 3;
            }
        }
    }
    else
    {
        Node* node = apObj->unk20();
        if (node)
        {
            int count = node->count132;
            for (int index = 0; index < count; ++index)
            {
                Node* child = node->children128[index];
                if (child && !(child->flag108 & 1))
                    RenderDebugGeo_Recursive(child, apAccumulator);
            }
        }
    }
}
}   // namespace ns_RenderDebugGeo_Recursive

// @f4 0x14282f790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderAccumulator_lambda_d0967536_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderAccumulator_lambda_d0967536_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderAccumulator_lambda_d0967536_operator_call

// @f4 0x14282f820  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BSShaderAccumulator_lambda_84e2b824_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, item);
    return true;
}

// @f4 0x14282f840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderAccumulator_lambda_84e2b824_helper_func_cdecl {
struct ResourceRegistry;
struct ResourceEntry;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(ResourceRegistry* registry, ResourceEntry* const& entry);

bool BSShaderAccumulator_lambda_84e2b824_helper_func_cdecl(ResourceEntry* const& aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderAccumulator_lambda_84e2b824_helper_func_cdecl

// @f4 0x14282f8a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShaderAccumulator_dtor(void*, int);

void* BSShaderAccumulator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShaderAccumulator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14282f920  bsshader/BSBatchRenderer.h:469
namespace ns_BSBatchRenderer_ClearAlphaLists {
// BSBatchRenderer::ClearAlphaLists  // src: PDB 1.10.155

// The renderer's per-thread scratch slot that ClearAlphaLists resets.
// src: PDB 1.10.155 (thread-local, .tls + 0x1568)
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;

class BSBatchRenderer {
public:
    // One 40-byte geometry group; ClearPasses is defined elsewhere.
    class GeometryGroup {
    public:
        void ClearPasses(int pass);

        uint8_t unk00[0x28];
    };

    void ClearAlphaLists();

    uint8_t unk0000[0x410];
    GeometryGroup* m_pGeometryGroup;   // +0x410
    uint32_t m_uAlphaListCount;        // +0x418
    uint8_t unk041c[4];
    GeometryGroup* m_pAlphaLists;      // +0x420
};

void BSBatchRenderer::ClearAlphaLists()
{
    m_pGeometryGroup->ClearPasses(13);

    while (m_uAlphaListCount > 0) {
        m_pAlphaLists[m_uAlphaListCount - 1].ClearPasses(13);
        --m_uAlphaListCount;
    }

    BSBatchRenderer_pCurrentAlphaGroup = 0;
}
}   // namespace ns_BSBatchRenderer_ClearAlphaLists

// @f4 0x14282f9e0  bsshader/BSShaderAccumulator.h:71
namespace ns_BSShaderAccumulator_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSShaderAccumulator_ms_RTTI;

class BSShaderAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderAccumulator::GetRTTI() const
{
    return &BSShaderAccumulator_ms_RTTI;
}
}   // namespace ns_BSShaderAccumulator_GetRTTI

// @f4 0x14282f9f0  gamebryo/corelibs/nimain/NiAlphaAccumulator.inl:37
// NiAlphaAccumulator_GetSortByClosestPoint: byte getter at offset 0x51.
// src: reasoned â€” movzx of a byte field.
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    char pad50;
    unsigned char value51;
};

unsigned char NiAlphaAccumulator_GetSortByClosestPoint(Self* self) {
    return self->value51;
}

// @f4 0x14282fa00  bsshader/BSBatchRenderer.h:458
namespace ns_BSBatchRenderer_IsAlphaGroupZPrePass {
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;  // a per-thread flag in .tls (offset 0x1560)

// Returns this thread's flag at .tls offset 0x1560.
bool BSBatchRenderer_IsAlphaGroupZPrePass()
{
    return BSBatchRenderer_bAlphaGroupZPrePass;
}
}   // namespace ns_BSBatchRenderer_IsAlphaGroupZPrePass

// @f4 0x14282fa20  bsshader/BSBatchRenderer.h:457
extern __declspec(thread) int32_t BSBatchRenderer_iGroupingAlphas;  // a per-thread counter in .tls (offset 0x1564)

// True when this thread's counter at .tls offset 0x1564 is positive.
bool BSBatchRenderer_IsGroupingAlphas()
{
    return BSBatchRenderer_iGroupingAlphas > 0;
}

// @f4 0x14282fa50  bsshader/BSMultiIndexTriShape.h:71
namespace ns_BSMultiIndexTriShape_QAdditionalShaderProperty {
    struct BSMultiIndexTriShape { char m_pad[1];
    BSMultiIndexTriShape* QAdditionalShaderProperty();
};
BSMultiIndexTriShape* BSMultiIndexTriShape::QAdditionalShaderProperty() { return (BSMultiIndexTriShape*)(this + 0x1c0); }
}   // namespace ns_BSMultiIndexTriShape_QAdditionalShaderProperty

// @f4 0x14282fa60  bsshader/BSBatchRenderer.h:460
namespace ns_BSBatchRenderer_QAutoClearPasses {
// BSBatchRenderer_QAutoClearPasses: returns the byte at +0x350.
// src: reasoned (name unknown)
struct BSBatchRenderer {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint8_t  bAutoClearPasses;  // 350

    uint8_t BSBatchRenderer_QAutoClearPasses();
};

uint8_t BSBatchRenderer::BSBatchRenderer_QAutoClearPasses()
{
    return bAutoClearPasses;
}
}   // namespace ns_BSBatchRenderer_QAutoClearPasses

// @f4 0x14282fa70  bsshader/BSBatchRenderer.h:334
namespace ns_BSBatchRenderer_QHasActivePasses {
struct Slot {
    uint32_t id;
    uint32_t extra;
};
struct BSBatchRenderer {
    char pad00[0x2e0];
    Slot slots[1];  // 2E0
    bool QHasActivePasses(uint32_t index);
};

// True when slot index (+0x2e0, 8 bytes each) is in use (id not 0xffff).
bool BSBatchRenderer::QHasActivePasses(uint32_t aiShader)
{
    return slots[aiShader].id != 0xFFFF;
}
}   // namespace ns_BSBatchRenderer_QHasActivePasses

// @f4 0x14282fa90  gamebryo/corelibs/nimain/NiAVObject.h:235
namespace ns_NiAVObject_QInInstanceGroup {
struct NiAVObject {
    char pad00[0x108];
    uint64_t m_uFlags;  // 108
    uint32_t QInInstanceGroup();
};

// Bit 35 of the flags at +0x108.
uint32_t NiAVObject::QInInstanceGroup()
{
    return (m_uFlags >> 35) & 1;
}
}   // namespace ns_NiAVObject_QInInstanceGroup

// @f4 0x14282faa0  bsshader/ImageSpaceManager.h:557
namespace ns_ImageSpaceManager_QPartialScreenTriShape {
class BSTriShape;
struct ImageSpaceManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pEffectList_m_pBase;
    uint64_t unk20;
    uint64_t spScreenTriShape;
    uint64_t spScreenTriShapeColors;
    uint64_t spDynamicScreenTriShape;
    BSTriShape* spPartialScreenTriShape;
    BSTriShape* QPartialScreenTriShape();
};

BSTriShape* ImageSpaceManager::QPartialScreenTriShape() {
    return spPartialScreenTriShape;
}
}   // namespace ns_ImageSpaceManager_QPartialScreenTriShape

// @f4 0x14282fab0  bsshader/BSBatchRenderer.h:462
struct BSBatchRenderer {
    char pad00[0x358];
    void* entries[1];  // 358
    void RenderGeometryGroup(int32_t index, bool flag);
};
void BSBatchRenderer_GeometryGroup_Render(void* entry, bool flag);

// Calls BSBatchRenderer_GeometryGroup_Render on entry index of the array at +0x358.
void BSBatchRenderer::RenderGeometryGroup(int32_t index, bool flag)
{
    BSBatchRenderer_GeometryGroup_Render(entries[index], flag);
}

// @f4 0x14282fad0  bsshader/ImageSpaceEffectRefraction.h:50

extern unsigned char ImageSpaceEffectRefraction_bActive;

void ImageSpaceEffectRefraction::SetActive()
{
    ImageSpaceEffectRefraction_bActive = 1;
}


// @f4 0x14282fae0  bsshader/BSShaderProperty.h:549
namespace ns_BSShaderProperty_SetLastAccumTime {
struct BSShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    int uiLastAccumTime;
    void SetLastAccumTime(unsigned int value);
};

void BSShaderProperty::SetLastAccumTime(unsigned int auiTime) {
    uiLastAccumTime = auiTime;
}
}   // namespace ns_BSShaderProperty_SetLastAccumTime

// @f4 0x14282faf0  bsshader/BSShaderPropertyLightData.h:49

void BSShaderPropertyLightData::SetLightListChanged(unsigned int value) {
    uiLightListChanged = value;
}

// @f4 0x142b4bbb0  bsshader/BSShaderAccumulator.cpp:82
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderAccumulator_ms_RTTI;
extern TypeInfo NiAlphaAccumulator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderAccumulator type by name.  src: STRING "BSShaderAccumulator"
void init_BSShaderAccumulator_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderAccumulator_ms_RTTI, "BSShaderAccumulator", &NiAlphaAccumulator_ms_RTTI);
}
