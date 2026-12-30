// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint2.h"
#include "NiTransform.h"
#include "types/BSLeafAnimNode.h"
#include "types/BSTreeNode.h"

// @f4 0x1428809b0  bsshader/BSBatchRenderer.cpp:1311
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#define NIPOINT2_SPECIAL_MEMBERS


class BSGeometry;
class BSTriShape;
class BSRenderPass;

// GetSegmentedShapeParams has internal linkage.
extern void GetSegmentedShapeParams(class BSTriShape *apShape, class BSRenderPass *apPass, unsigned char &auiNumDraws,
                          unsigned int *apuiStartIndex, unsigned int *apuiNumIndices);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext
{
    unsigned prev;
    MemoryContext(unsigned context) : prev(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContext()
    {
        etMemContextS = prev;
    }
};

extern bool BSBatchRenderer_bRegisterCommandBuffers, BSShaderManager_St_bLODFadeInProgress;
extern float BSShaderManager_St_fTimerValues_0, BSShaderManager_St_fLandLOFadeSeconds, BSShaderManager_St_kfGriddArrayLerpStart, BSShaderManager_St_fLeafAnimDampenDistStartSPU, BSShaderManager_St_fLeafAnimDampenDistEndSPU;
extern float BSShaderManager_fWindAngle, BSShaderManager_St_fTimerValues_5, BSShaderManager_fWindMinSpeed, BSShaderManager_fWindMaxSpeed, BSShaderManager_fWindFrequency;
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMIdentityR3;

static inline NiPoint2 &operator+=(NiPoint2 &a, const NiPoint2 &b)
{
    a.x += b.x;
    a.y += b.y;
    return a;
}
static inline NiPoint2 &operator*=(NiPoint2 &a, float f)
{
    a.x *= f;
    a.y *= f;
    return a;
}
static inline NiPoint2 operator-(const NiPoint2 &a, const NiPoint2 &b)
{
    NiPoint2 result = a;
    result -= b;
    return result;
}
static inline NiPoint2 operator*(const NiPoint2 &a, float f)
{
    NiPoint2 result = a;
    result *= f;
    return result;
}
static inline NiPoint2 operator+(const NiPoint2 &a, const NiPoint2 &b)
{
    NiPoint2 result = a;
    result += b;
    return result;
}
extern NiPoint2 BSShaderManager_St_kOldGridArrayCenter_x, BSShaderManager_St_kGridArrayCenter_x;
class BSShader
{
  public:
    char shaderState[0x18];
    int iShaderType;
    void SetupBoneMatrices(const BSGeometry &arGeometry, float *apDest, float *apPreviousBonesDest,
                           unsigned int auiDestSize);
};

static __forceinline void WriteMatrix(const NiTransform &transform, float *dest)
{
    const NiPoint4 *rotate = transform.m_Rotate.m_pEntry;
    __m128 w = _mm_load_ps(&transform.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(w, w, 255);
    w = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(_mm_and_ps(w, DirectX_g_XMMask3)), _mm_castps_si128(DirectX_g_XMIdentityR3)));

    __m128 x = _mm_mul_ps(scale, _mm_load_ps(rotate[0].m_pt));
    __m128 y = _mm_mul_ps(scale, _mm_load_ps(rotate[1].m_pt));
    __m128 xy0 = _mm_shuffle_ps(x, y, 0x44);
    __m128 xy1 = _mm_shuffle_ps(x, y, 0xee);
    __m128 z = _mm_mul_ps(scale, _mm_load_ps(rotate[2].m_pt));
    __m128 zw0 = _mm_shuffle_ps(z, w, 0x44);
    __m128 zw1 = _mm_shuffle_ps(z, w, 0xee);

    const __m128 &col0 = _mm_shuffle_ps(xy0, zw0, 0x88);
    const __m128 &col1 = _mm_shuffle_ps(xy0, zw0, 0xdd);
    const __m128 &col2 = _mm_shuffle_ps(xy1, zw1, 0x88);
    const __m128 &col3 = _mm_shuffle_ps(xy1, zw1, 0xdd);
    _mm_storeu_ps(dest, col0);
    _mm_storeu_ps(dest + 4, col1);
    _mm_storeu_ps(dest + 8, col2);
    _mm_storeu_ps(dest + 12, col3);
}

struct GeometryVTable
{
    void *base[0x1e8 / 8];
    void *(*GetRendererData)(BSGeometry *);
};

class BSGeometry
{
  public:
    GeometryVTable *vtable;
    char sceneState[0x70 - 8];
    NiTransform m_kWorld;
    char m_kWorldBound[0x10];
    NiTransform m_kPreviousWorld;
    char geometryState[0x58];
    unsigned char ucType;
};

class BSTriShape : public BSGeometry
{
};



struct ParentNode;
struct NodeVTable
{
    void *base[0x220 / 8];
    BSTreeNode *(*AsTree)(ParentNode *);
    BSLeafAnimNode *(*AsLeaf)(ParentNode *);
};

struct ParentNode
{
    NodeVTable *vtable;
    char scene[0xbc - 8];
    float radius;
};
extern ParentNode *BSFadeNode_spNullFadeNode;
struct BSShaderProperty
{
    char shadeState[0x30];
    unsigned __int64 ulFlags;
    char data[0x48 - 0x38];
    ParentNode *pFadeNode;
    char materialState[0x70 - 0x50];
};

struct TreeShaderProperty : BSShaderProperty
{
    char treeParameters[0xf4 - 0x70];
    float fade;
};

struct PassData
{
    unsigned header;
    unsigned char numDraws;
    unsigned boneSize;
    char bufferInfo[8];
    unsigned startIndex[10], numIndices[10];
    unsigned segmentState[2];
    void *rendererData;
    unsigned centreOffset, leafOffset, treeOffset;
};

class BSRenderPass
{
  public:
    char *pCommandBuffer;
    float *Output(unsigned offset)
    {
        return reinterpret_cast<float *>(pCommandBuffer + sizeof(PassData) + GetPassData()->boneSize + offset);
    }
    PassData *GetPassData() const
    {
        return reinterpret_cast<PassData *>(pCommandBuffer);
    }
    BSShader *pShader;
    BSShaderProperty *pShaderProperty;
    BSGeometry *pGeometry;
};

static inline float ApproximateSquareRoot(float value)
{
    union
    {
        float f;
        int bits;
    } estimate;
    estimate.f = value;
    estimate.bits = 0x5f3759df - (estimate.bits >> 1);
    float inverse = estimate.f;
    return (1.5f - (0.5f * value) * inverse * inverse) * inverse * value;
}

class BSBatchRenderer
{
  public:
    enum GEOMETRY_GROUP_ENUM
    {
        kNone = -1,
        kLast = 22
    };
    class GeometryGroup;
    char passState[0x358];
    GeometryGroup *pGeometryGroupsA[23];
    void RegisterPass(BSRenderPass *apRenderPass);
    void RegisterPassGeometryGroup(BSRenderPass *apRenderPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAddToFront);

  protected:
    void RegisterPassImpl(BSRenderPass *apRenderPass);
    void RegisterGeometryGroupPassImpl(BSRenderPass *apRenderPass, GEOMETRY_GROUP_ENUM aGroup,
                                       GeometryGroup *apGeometryGroup, bool aAddToFront);
    void Dispatch(BSRenderPass *apRenderPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAddToFront);
};

namespace BSMTAManager
{
bool QEnabled();
void DeferRegisterBatchRendererPass(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass);
void DeferRegisterGeometryGroupPass(BSBatchRenderer *apBatchRenderer, BSRenderPass *apRenderPass,
                                    BSBatchRenderer::GEOMETRY_GROUP_ENUM aGroup,
                                    BSBatchRenderer::GeometryGroup *apGeometryGroup, bool aAddToFront);
} // namespace BSMTAManager
extern bool BSMTAManager_QIsExecuting(); // BSMTAManager::QIsExecuting

__forceinline void BSBatchRenderer::Dispatch(BSRenderPass *apRenderPass, GEOMETRY_GROUP_ENUM aeGroup,
                                             bool abAddToFront)
{
    GeometryGroup *group = pGeometryGroupsA[aeGroup];
    if (BSMTAManager::QEnabled() && BSMTAManager_QIsExecuting())
        BSMTAManager::DeferRegisterGeometryGroupPass(this, apRenderPass, aeGroup, group, abAddToFront);
    else
        RegisterGeometryGroupPassImpl(apRenderPass, aeGroup, group, abAddToFront);
}

// src: PC_PDB_2019 0x1428809b0
void BSBatchRenderer::RegisterPassGeometryGroup(BSRenderPass *apRenderPass, GEOMETRY_GROUP_ENUM aeGroup,
                                                bool abAddToFront)
{
    MemoryContext context(30);
    PassData *data = apRenderPass->GetPassData();
    if (data && BSBatchRenderer_bRegisterCommandBuffers)
    {
        if (data->boneSize)
        {
            apRenderPass->pShader->SetupBoneMatrices(
                *apRenderPass->pGeometry, reinterpret_cast<float *>(data + 1),
                reinterpret_cast<float *>(reinterpret_cast<char *>(data + 1) +
                                          (size_t(apRenderPass->GetPassData()->boneSize) >> 1)),
                data->boneSize >> 1);
        }
        else if ((apRenderPass->pShaderProperty->ulFlags & (1ull << 39)) > 0)
        {
            WriteMatrix(apRenderPass->pGeometry->m_kWorld, apRenderPass->Output(0));
            if (apRenderPass->pShader->iShaderType == 4)
                WriteMatrix(apRenderPass->pGeometry->m_kPreviousWorld, apRenderPass->Output(64));
        }
        if (data->centreOffset != ~0u)
        {
            float fraction = (BSShaderManager_St_fTimerValues_0 - BSShaderManager_St_kfGriddArrayLerpStart) / (BSShaderManager_St_fLandLOFadeSeconds * 6.0f);
            if (fraction < 0)
                fraction = 0;
            else if (fraction > 1)
                fraction = 1;
            NiPoint2 lerpedcenter = BSShaderManager_St_kOldGridArrayCenter_x + (BSShaderManager_St_kGridArrayCenter_x - BSShaderManager_St_kOldGridArrayCenter_x) * fraction;
            if (fraction == 1)
                BSShaderManager_St_bLODFadeInProgress = false;
            float *out = apRenderPass->Output(data->centreOffset);
            _mm_store_ss(&out[0], _mm_set_ss(lerpedcenter.x - apRenderPass->pGeometry->m_kWorld.m_Translate.x));
            _mm_store_ss(&out[1], _mm_set_ss(lerpedcenter.y - apRenderPass->pGeometry->m_kWorld.m_Translate.y));
        }
        if (data->leafOffset != ~0u)
        {
            ParentNode *parent = apRenderPass->pShaderProperty->pFadeNode;
            BSLeafAnimNode *leaf = parent ? parent->vtable->AsLeaf(parent) : 0;
            float distance = leaf ? ApproximateSquareRoot(leaf->fSqrDistanceToCamera) : 0;
            float low = BSShaderManager_St_fLeafAnimDampenDistStartSPU, high = BSShaderManager_St_fLeafAnimDampenDistEndSPU;
            float amplitude = leaf ? leaf->GetAdjustedAmplitude() : 1.0f;
            float power = amplitude + (-amplitude) * ((distance - low) / (high - low));
            if (power < 0)
                power = 0;
            amplitude = amplitude < power ? amplitude : power;
            float diameter = parent && parent->radius > 0 ? parent->radius * 2 : 3.402823466e38f;
            float *out = apRenderPass->Output(data->leafOffset);
            out[0] = diameter;
            out[1] = 0;
            out[2] = leaf ? amplitude : 0;
            out[3] = leaf ? leaf->fLeafFrequency : 1.0f;
        }
        if (data->treeOffset != ~0u)
        {
            ParentNode *parent = apRenderPass->pShaderProperty->pFadeNode;
            BSTreeNode *tree = parent != BSFadeNode_spNullFadeNode && parent ? parent->vtable->AsTree(parent) : 0;
            float *out = apRenderPass->Output(data->treeOffset);
            _mm_store_ss(&out[0], _mm_set_ss(BSShaderManager_fWindAngle));
            if (apRenderPass->pShaderProperty->ulFlags & (3ull << 60))
                out[1] = static_cast<TreeShaderProperty *>(apRenderPass->pShaderProperty)->fade;
            else
                out[1] = 0.0f;
            out[2] = tree ? tree->fPreviousTimer : 0;
            out[3] = BSShaderManager_St_fTimerValues_5 * 0.0016666667f * 6.28318f;
            if (tree)
                tree->fPreviousTimer = out[3];
            out[4] = BSShaderManager_fWindMinSpeed * 300.0f;
            out[5] = BSShaderManager_fWindMaxSpeed * 300.0f;
            out[6] = BSShaderManager_fWindFrequency;
        }
        if (apRenderPass->pGeometry->ucType == 4 || apRenderPass->pGeometry->ucType == 8)
        {
            GetSegmentedShapeParams(static_cast<BSTriShape *>(apRenderPass->pGeometry), apRenderPass, data->numDraws,
                          data->startIndex, data->numIndices);
            data->rendererData = apRenderPass->pGeometry->vtable->GetRendererData(apRenderPass->pGeometry);
        }
        if (aeGroup == kNone)
        {
            RegisterPass(apRenderPass);
            return;
        }
        Dispatch(apRenderPass, aeGroup, abAddToFront);
    }
    else if (aeGroup == kNone)
    {
        MemoryContext inner(30);
        apRenderPass->pShader->SetupBoneMatrices(*apRenderPass->pGeometry, 0, 0, 0);
        if (BSMTAManager::QEnabled() && BSMTAManager_QIsExecuting())
            BSMTAManager::DeferRegisterBatchRendererPass(this, apRenderPass);
        else
            RegisterPassImpl(apRenderPass);
        return;
    }
    else
    {
        apRenderPass->pShader->SetupBoneMatrices(*apRenderPass->pGeometry, 0, 0, 0);
        Dispatch(apRenderPass, aeGroup, abAddToFront);
    }
}
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
