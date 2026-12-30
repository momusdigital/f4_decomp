// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiPoint3.h"
#include "shared/BSShader.h"
#include "types/ID3D11Buffer.h"

// @f4 0x14289dd10  bsshader/shaders/BSLightingShader.cpp:595
namespace ns_BSLightingShader_SetupGeometry {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
};
struct XMFLOAT4X4 {
    float m[4][4];
};
} // namespace DirectX
using DirectX::XMMATRIX;
using DirectX::XMFLOAT4X4;

struct Float4x3 {
    __m128 r[3];
};
static __forceinline XMMATRIX XMLoadFloat4x4(const XMFLOAT4X4 *source) {
    XMMATRIX m;
    m.r[0] = _mm_loadu_ps(source->m[0]);
    m.r[1] = _mm_loadu_ps(source->m[1]);
    m.r[2] = _mm_loadu_ps(source->m[2]);
    m.r[3] = _mm_loadu_ps(source->m[3]);
    return m;
}
static __forceinline void StoreTransposed(Float4x3 &dest, const XMMATRIX &m) {
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xdd);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xdd);
    dest.r[0] = result.r[0];
    dest.r[1] = result.r[1];
    dest.r[2] = result.r[2];
}

class BSMultiIndexTriShape;
class BSGeometry;
struct BSGeometryVtbl {
    void *methods[64];
    BSMultiIndexTriShape *(*AsMultiIndexTriShape)(BSGeometry *);
};
struct NiAlphaProperty {
    char propertyData[0x2a];
    unsigned char alphaTestRef;
};
class BSGeometry {
public:
    BSGeometryVtbl *vtbl;
    char objectData[0x68];
    NiTransform world;
    char boundData[0x80];
    NiAlphaProperty *alphaProperty;
    BSMultiIndexTriShape *AsMultiIndexTriShape() { return vtbl->AsMultiIndexTriShape(this); }
};
class BSMultiIndexTriShape : public BSGeometry {
public:
    char shapeData[0x17c - 0x140];
    XMFLOAT4X4 projection;
};
struct BSFadeNode {
    char nodeData[0x13c];
    float currentFade;
    char fadeData[0x1a0 - 0x140];
    float currentDecalFade;
};
struct BSLightingShaderMaterial {
    char materialData[0x88];
    float specularPower;
    float subsurfaceRolloff;
    char lightingData[0x170 - 0x90];
    float landOffsetX, landOffsetY;
};
class BSLightingShaderProperty {
public:
    char propertyData[0x28];
    float alpha;
    int lastRenderPassState;
    unsigned __int64 flags;
    char passData[0x10];
    BSFadeNode *fadeNode;
    char effectData[8];
    BSLightingShaderMaterial *material;
    char lightingData[0xd4 - 0x60];
    unsigned int forcedDarkness;
    bool GetFlag(unsigned bit) const { return (flags & (1ui64 << bit)) > 0; }
};
class BSRenderPass {
public:
    char linkAndShader[0x10];
    BSLightingShaderProperty *property;
    BSGeometry *geometry;
    char passData[0x4c - 0x20];
    unsigned char accumulationHint;
    unsigned char extraParam;
    unsigned char lodMode;
    bool IsSingleLevel() const { return (lodMode & 0x80u) > 0; }
    unsigned char passPad;
    unsigned char numLights;
};
struct ShaderLayout {
    char shaderData[0x58];
    unsigned char slots[0x28];
};
namespace BSGraphics {
class VertexShader : public ShaderLayout {};
class PixelShader : public ShaderLayout {};
enum ConstantGroupLevel { PerGeometry = 2 };
class ConstantGroup {
public:
    void *buffer;
    float *data;
};
void CheckCurrentThread();
} // namespace BSGraphics
using BSGraphics::ConstantGroup;

struct RendererState {
    unsigned dirty;
    char shaderState[0xa4];
    unsigned alphaBlendWrite;
    unsigned stencilMode;
    unsigned stencilPad;
    unsigned stencilRef;
    unsigned rasterPad;
    unsigned depthBias;
    char resourceState[0x630 - 0xc0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
};
namespace BSGraphics {
class Context {
public:
    ConstantGroup &GetConstantBuffer(VertexShader *, ConstantGroupLevel);
    ConstantGroup &GetConstantBuffer(PixelShader *, ConstantGroupLevel);
    char deviceData[0x1b70];
    RendererState state;
};
} // namespace BSGraphics
struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct Device;
typedef void (*BindBuffers)(Device *, unsigned, unsigned, void *const *);
struct DeviceMethods {
    void *baseMethods[7];
    BindBuffers VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(Device *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(Device *, void *, unsigned);
    BindBuffers PSSetConstantBuffers;
};
struct Device {
    DeviceMethods *methods;
};

extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern __declspec(thread) Device *BSGraphics_pContext;
extern BSGraphics::VertexShader *BSShader_pCurrentVertexShader;
extern BSGraphics::PixelShader *BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4];
extern Float4x3 BSGraphics_Renderer_GetShaderConstantPointer_tmp;

class BSUtilities {
public:
    static void GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, XMMATRIX &aOut);
};
namespace BSLightingShaderPixelConstants {
unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique);
}
namespace {
void GenerateProjectionMatrix(const NiTransform &aObjectWorldTrans, XMMATRIX &arOutProjection, bool abModelSpace);
}

static inline RendererState &CurrentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void MapGroup(ConstantGroup *group) {
    if (group->buffer) {
        MappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static __forceinline float *PixelParam(ConstantGroup *group, unsigned index) {
    unsigned char slot = BSShader_pCurrentPixelShader->slots[index];
    return slot != 255 ? group->data + slot : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
static __forceinline Float4x3 &VertexMatrixParam(ConstantGroup *group, unsigned index) {
    unsigned char slot = BSShader_pCurrentVertexShader->slots[index];
    return slot != 255 ? *reinterpret_cast<Float4x3 *>(group->data + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
}

class BSLightingShader : public BSShader {
public:
    unsigned int uiCurrentDecl;
    unsigned int uiCurrentTechniqueID;
protected:
    enum Space { ModelSpace, WorldSpace };
    static void GeometrySetupConstantWorld(ConstantGroup *apPerGeometryVS, const NiTransform &aWorld);
    static void GeometrySetupConstantLandBlendParams(
        ConstantGroup *apPerGeometryVS, const NiPoint3 &aTranslate, float afOffsetX, float afOffsetY);
    static void GeometrySetupConstantTreeParams(
        ConstantGroup *apPerGeometryVS, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantWorldViewProj(ConstantGroup *apPerGeometryVS, const NiTransform &aWorld);
    static void GeometrySetupConstantDirectionalLight(
        ConstantGroup *apPerGeometryPS, BSRenderPass *apPass, XMMATRIX &aInvworld, Space aeSpace);
    static void GeometrySetupConstantEmit(ConstantGroup *apPerGeometryPS, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantPointLights(
        ConstantGroup *apPerGeometryPS, BSRenderPass *apPass, XMMATRIX &aInvworld, int aiNumPointLights,
        int aiNumShadowPointLights, float afWorldScale, Space aeSpace);
    static void GeometrySetupConstantProjectedUVData(
        ConstantGroup *apPerGeometryPS, BSMultiIndexTriShape *apTriShape, BSLightingShaderProperty *apProperty);
    static void GeometrySetupConstantEyePosition(
        ConstantGroup *apPerGeometryVS, XMMATRIX &aInvworld, Space aeSpace);
public:
    virtual void SetupGeometry(BSRenderPass *apCurrentPass);
};

// src: PC_PDB_2019 0x14289dd10
void BSLightingShader::SetupGeometry(BSRenderPass *apCurrentPass) {
    BSGeometry *pGeometry = apCurrentPass->geometry;
    BSLightingShaderProperty *pProperty = apCurrentPass->property;
    const NiTransform &kWorld = pGeometry->world;
    Space eSpace = static_cast<Space>(!((uiCurrentTechniqueID >> 1) & 1));
    BSGraphics::VertexShader *vertexShader = BSShader_pCurrentVertexShader;
    BSGraphics::CheckCurrentThread();
    ConstantGroup *pPerGeometryVS = &BSGraphics_pCurContext->GetConstantBuffer(vertexShader, BSGraphics::PerGeometry);
    MapGroup(pPerGeometryVS);
    BSGraphics::PixelShader *pixelShader = BSShader_pCurrentPixelShader;
    BSGraphics::CheckCurrentThread();
    ConstantGroup *pPerGeometryPS = &BSGraphics_pCurContext->GetConstantBuffer(pixelShader, BSGraphics::PerGeometry);
    MapGroup(pPerGeometryPS);

    switch ((uiCurrentTechniqueID >> 8) & 0x3f) {
    case 1:
    case 11:
    case 16:
        if (!(uiCurrentTechniqueID & 2))
            GeometrySetupConstantWorld(pPerGeometryVS, pGeometry->world);
        *reinterpret_cast<unsigned int *>(PixelParam(pPerGeometryPS, 6)) = pProperty->forcedDarkness;
        eSpace = ModelSpace;
        break;
    case 8:
    case 19:
        GeometrySetupConstantLandBlendParams(pPerGeometryVS, pGeometry->world.m_Translate, pProperty->material->landOffsetX,
                      pProperty->material->landOffsetY);
        break;
    case 9:
    case 13:
    case 15:
    case 18:
        GeometrySetupConstantWorld(pPerGeometryVS, kWorld);
        break;
    case 12:
        if (!(uiCurrentTechniqueID & 0x20))
            GeometrySetupConstantTreeParams(pPerGeometryVS, pProperty);
        break;
    }

    if (!(uiCurrentTechniqueID & 2))
        GeometrySetupConstantWorldViewProj(pPerGeometryVS, kWorld);

    XMMATRIX d3dInvWorld;
    BSUtilities::GetInverseWorldMatrix(kWorld, false, d3dInvWorld);
    GeometrySetupConstantDirectionalLight(pPerGeometryPS, apCurrentPass, d3dInvWorld, eSpace);

    bool bSingleLevel = apCurrentPass->IsSingleLevel();
    float *pAlpha = PixelParam(pPerGeometryPS, 6);
    pAlpha[2] = pProperty->alpha;
    if (bSingleLevel)
        pAlpha[2] *= pProperty->fadeNode->currentFade;
    pAlpha = PixelParam(pPerGeometryPS, 6);
    float fAlpha = pProperty->alpha;
    if (apCurrentPass->IsSingleLevel())
        fAlpha *= pProperty->fadeNode->currentFade;
    pAlpha[2] = fAlpha;

    GeometrySetupConstantEmit(pPerGeometryPS, pProperty);

    BSLightingShaderMaterial *pMaterial = pProperty->material;
    if (BSShader_pCurrentPixelShader->slots[14] != 255) {
        BSLightingShaderPixelConstants::GetSize(14, 0);
        float *pSpecular = PixelParam(pPerGeometryPS, 14);
        float fPower = pMaterial->specularPower;
        if (fPower > 0.0f || fPower < 1.0f)
            fPower = 1.0f;
        pSpecular[0] = fPower;
        float fRolloff = 0.0f;
        if (pProperty->GetFlag(0))
            fRolloff = pMaterial->subsurfaceRolloff;
        pSpecular[1] = fRolloff;
        pSpecular[2] = fPower;
        pSpecular[3] = 1.0f;
    }

    int iNumLights = apCurrentPass->numLights - 1;
    if (iNumLights > 0) {
        float fWorldScale = kWorld.m_fScale;
        unsigned int uiTechnique = (uiCurrentTechniqueID >> 8) & 0x3f;
        if (uiTechnique == 1 || uiTechnique == 16)
            fWorldScale = 1.0f;
        GeometrySetupConstantPointLights(pPerGeometryPS, apCurrentPass, d3dInvWorld, iNumLights, 0, fWorldScale, eSpace);
    } else {
        PixelParam(pPerGeometryPS, 1)[3] = 0.0f;
    }

    float *pAlphaTest = PixelParam(pPerGeometryPS, 8);
    NiAlphaProperty *pAlphaProperty = apCurrentPass->geometry->alphaProperty;
    if (pAlphaProperty) {
        float fRef = pAlphaProperty->alphaTestRef * 0.003921568859368563f + 0.0039215292781591415f;
        if (pAlphaProperty->alphaTestRef == 4)
            fRef += 0.003921568859368563f;
        *pAlphaTest = fRef;
    } else {
        *pAlphaTest = 0.0f;
    }

    if (uiCurrentTechniqueID & 8) {
        if (pGeometry->AsMultiIndexTriShape()) {
            XMMATRIX kProjection = XMLoadFloat4x4(&static_cast<BSMultiIndexTriShape *>(pGeometry)->projection);
            StoreTransposed(VertexMatrixParam(pPerGeometryVS, 25), kProjection);
            GeometrySetupConstantProjectedUVData(pPerGeometryPS, static_cast<BSMultiIndexTriShape *>(pGeometry), pProperty);
        } else {
            XMMATRIX ktextureProj;
            GenerateProjectionMatrix(kWorld, ktextureProj, ((uiCurrentTechniqueID >> 8) & 0x3f) == 1);
            StoreTransposed(VertexMatrixParam(pPerGeometryVS, 25), ktextureProj);
            GeometrySetupConstantProjectedUVData(pPerGeometryPS, 0, pProperty);
        }
    }

    if (pProperty->GetFlag(36)) {
        RendererState &state = CurrentState();
        if (state.depthBias != 0) {
            state.dirty |= 8;
            state.depthBias = 0;
        }
    }

    GeometrySetupConstantEyePosition(pPerGeometryVS, d3dInvWorld, eSpace);

    if (apCurrentPass->accumulationHint == 10) {
        BSFadeNode *pFadeNode = pProperty->fadeNode;
        float fFade = apCurrentPass->IsSingleLevel() ? pFadeNode->currentFade : pFadeNode->currentDecalFade;
        unsigned int uiRef = static_cast<unsigned char>(static_cast<unsigned int>(fFade * 31.0f));
        RendererState &state = CurrentState();
        if (state.stencilMode != 11 || state.stencilRef != uiRef) {
            state.dirty |= 4;
            state.stencilMode = 11;
            state.stencilRef = uiRef;
        }
    }
    if (!pProperty->GetFlag(32)) {
        RendererState &state = CurrentState();
        if (state.alphaBlendWrite != 1) {
            state.dirty |= 4;
            state.alphaBlendWrite = 1;
        }
    }
    if (!pProperty->GetFlag(31)) {
        RendererState &state = CurrentState();
        if (state.alphaBlendWrite != 0) {
            state.dirty |= 4;
            state.alphaBlendWrite = 0;
        }
    }

    BSGraphics::CheckCurrentThread();
    if (pPerGeometryVS->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pPerGeometryVS->buffer, 0);
    if (pPerGeometryPS->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pPerGeometryPS->buffer, 0);
    BSGraphics::CheckCurrentThread();
    RendererState &bindings = CurrentState();
    if (pPerGeometryVS->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPerGeometryVS->buffer);
        bindings.vertexConstants = pPerGeometryVS->buffer;
    }
    if (pPerGeometryPS->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPerGeometryPS->buffer);
        bindings.pixelConstants = pPerGeometryPS->buffer;
    }
}
}   // namespace ns_BSLightingShader_SetupGeometry

// @f4 0x14289fc20  bsshader/shaders/BSLightingShader.cpp:1209
namespace ns_BSLightingShader_GeometrySetupConstantLandBlendParams {
struct ID3D11VertexShader;

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };
}

class NiPoint2
{
public:
    float x, y;

    NiPoint2& operator-=(const NiPoint2& rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        return *this;
    }

    NiPoint2 operator*(float scale) const
    {
        NiPoint2 result = *this;
        result.x *= scale;
        result.y *= scale;
        return result;
    }

    NiPoint2 operator+(const NiPoint2& rhs) const
    {
        NiPoint2 result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        return result;
    }
};

inline NiPoint2 operator-(NiPoint2 lhs, const NiPoint2& rhs)
{
    return lhs -= rhs;
}

extern "C" BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern "C" float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];  // tmp, used when the shader omits the constant
extern "C" float BSShaderManager_St_fTimerValues_0;
extern "C" float BSShaderManager_St_fLandLOFadeSeconds;
extern "C" float BSShaderManager_St_kfGriddArrayLerpStart;
extern "C" NiPoint2 BSShaderManager_St_kOldGridArrayCenter_x;
extern "C" NiPoint2 BSShaderManager_St_kGridArrayCenter_x;
extern "C" bool BSShaderManager_St_bLODFadeInProgress;

class BSLightingShader
{
    static void GeometrySetupConstantLandBlendParams(BSGraphics::ConstantGroup* apPerGeometryVS,
        const NiPoint3& aTranslate, float afOffsetX, float afOffsetY);
};

// src: PC_PDB_2019 0x14289fc20
void BSLightingShader::GeometrySetupConstantLandBlendParams(BSGraphics::ConstantGroup* apPerGeometryVS,
    const NiPoint3& aTranslate, float afOffsetX, float afOffsetY)
{
    const unsigned char offset = BSShader_pCurrentVertexShader->ConstantTable[4];
    float* params = offset != 0xff ? apPerGeometryVS->pData + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp;

    const float ratio = (BSShaderManager_St_fTimerValues_0 - BSShaderManager_St_kfGriddArrayLerpStart) / (BSShaderManager_St_fLandLOFadeSeconds * 5.0f);
    float blend = 0.0f;
    if (ratio >= 0.0f)
    {
        blend = ratio;
        if (ratio > 1.0f)
            blend = 1.0f;
    }

    const NiPoint2 lerpedcenter = BSShaderManager_St_kOldGridArrayCenter_x + (BSShaderManager_St_kGridArrayCenter_x - BSShaderManager_St_kOldGridArrayCenter_x) * blend;
    if (blend == 1.0f)
        BSShaderManager_St_bLODFadeInProgress = false;

    params[0] = afOffsetX;
    params[1] = afOffsetY;
    params[2] = lerpedcenter.x - aTranslate.x;
    params[3] = lerpedcenter.y - aTranslate.y;
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantLandBlendParams

// @f4 0x14289fe40  bsshader/shaders/BSLightingShader.cpp:1180

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class BSLeafAnimNode;

class BSFadeNode {
public:
    // placeholder slots, not used here
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual BSLeafAnimNode* IsLeafAnimNode();   // guess: BSFadeNode returns null, BSLeafAnimNode returns this
};

class BSLeafAnimNode : public BSFadeNode {
public:
    float GetAdjustedAmplitude() const;

    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    float fDistanceSquared;   // guess: squared distance to the camera
    float fUnknown1C4;        // meaning unknown
    float fFrequency;         // guess
};

class BSLightingShaderProperty {
public:
    uint64_t uiUnknown000;   // meaning unknown
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    BSFadeNode* pFadeNode;   // guess
};

class ShadowSceneNode {
public:
    uint64_t uiUnknown000;   // meaning unknown
    uint64_t uiUnknown008;   // meaning unknown
    uint64_t uiUnknown010;   // meaning unknown
    uint64_t uiUnknown018;   // meaning unknown
    uint64_t uiUnknown020;   // meaning unknown
    uint64_t uiUnknown028;   // meaning unknown
    uint64_t uiUnknown030;   // meaning unknown
    uint64_t uiUnknown038;   // meaning unknown
    uint64_t uiUnknown040;   // meaning unknown
    uint64_t uiUnknown048;   // meaning unknown
    uint64_t uiUnknown050;   // meaning unknown
    uint64_t uiUnknown058;   // meaning unknown
    uint64_t uiUnknown060;   // meaning unknown
    uint64_t uiUnknown068;   // meaning unknown
    uint64_t uiUnknown070;   // meaning unknown
    uint64_t uiUnknown078;   // meaning unknown
    uint64_t uiUnknown080;   // meaning unknown
    uint64_t uiUnknown088;   // meaning unknown
    uint64_t uiUnknown090;   // meaning unknown
    uint64_t uiUnknown098;   // meaning unknown
    uint64_t uiUnknown0A0;   // meaning unknown
    uint64_t uiUnknown0A8;   // meaning unknown
    uint64_t uiUnknown0B0;   // meaning unknown
    uint64_t uiUnknown0B8;   // meaning unknown
    uint64_t uiUnknown0C0;   // meaning unknown
    uint64_t uiUnknown0C8;   // meaning unknown
    uint64_t uiUnknown0D0;   // meaning unknown
    uint64_t uiUnknown0D8;   // meaning unknown
    uint64_t uiUnknown0E0;   // meaning unknown
    uint64_t uiUnknown0E8;   // meaning unknown
    uint64_t uiUnknown0F0;   // meaning unknown
    uint64_t uiUnknown0F8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    uint64_t uiUnknown318;   // meaning unknown
    uint64_t uiUnknown320;   // meaning unknown
    float fUnknown328;   // meaning unknown
};

extern uint8_t* BSShader_pCurrentVertexShader;            // per-geometry constant slot table (guess)
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];            // pdb: tmp
extern float BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_St_fLeafAnimDampenDistStartSPU;               // fade start distance (guess)
extern float BSShaderManager_St_fLeafAnimDampenDistEndSPU;               // fade end distance (guess)
extern ShadowSceneNode* BSShaderManager_St;    // the main shadow scene node (guess)

class BSLightingShader {
protected:
    static void GeometrySetupConstantTreeParams(BSGraphics::ConstantGroup* apPerGeometryVS, BSLightingShaderProperty* apProperty);
};

inline float FastInvSqrt(float fValue) {
    float fHalf = fValue * 0.5f;
    *(int*)&fValue = 0x5f3759df - (*(int*)&fValue >> 1);
    return (1.5f - fHalf * fValue * fValue) * fValue;
}

// src: PC_PDB_2019 0x14289fe40
void BSLightingShader::GeometrySetupConstantTreeParams(BSGraphics::ConstantGroup* apPerGeometryVS, BSLightingShaderProperty* apProperty) {
    uint8_t ucSlot = BSShader_pCurrentVertexShader[0x6e];
    float* pParams = ucSlot != 0xff ? apPerGeometryVS->pData + ucSlot : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    BSLeafAnimNode* pLeaf = apProperty->pFadeNode->IsLeafAnimNode();
    pParams[0] = BSShaderManager_St_fTimerValues_5;
    pParams[1] = BSShaderManager_St->fUnknown328;
    float fDistance = pLeaf ? FastInvSqrt(pLeaf->fDistanceSquared) * pLeaf->fDistanceSquared : 0.0f;
    float fNear = BSShaderManager_St_fLeafAnimDampenDistStartSPU;
    float fFar = BSShaderManager_St_fLeafAnimDampenDistEndSPU;
    float fAmplitude = pLeaf ? pLeaf->GetAdjustedAmplitude() : 1.0f;
    float fScaled = (0.0f - fAmplitude) * ((fDistance - fNear) / (fFar - fNear)) + fAmplitude;
    float fClamped = 0.0f;
    if (fScaled >= fClamped) fClamped = fScaled;
    if (fAmplitude >= fClamped) fAmplitude = fClamped;
    pParams[2] = fAmplitude;
    pParams[3] = pLeaf ? pLeaf->fFrequency : 1.0f;
}
