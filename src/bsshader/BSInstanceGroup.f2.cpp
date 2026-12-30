// Functions of bsshader/BSInstanceGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include <emmintrin.h>
#include "shared/NiColor.h"
#include "types/BSFadeNode.h"
#include "types/BSEffectShaderData.h"
#include "types/BSLightingShaderMaterialBase.h"

// @f4 0x1428a1670  bsshader/BSInstanceGroup.cpp:133
namespace ns_BSInstanceGroup_CullInstances_BSCuller {
extern "C" float powf(float, float);

struct BSLightingShaderProperty {
    char shadeProperty[0x30];
    unsigned __int64 ulFlags;
    char renderPassLists[16];
    BSFadeNode *pFadeNode;
    BSEffectShaderData* pEffectData;
    unsigned __int64 GetFlag(unsigned n) const { return ulFlags & (1ull << n); }
    BSLightingShaderMaterialBase *pMaterial;
    char lightingData[0xb8 - 0x60];
    NiColor *pEmitColor;
    char emittanceSource[8];
    float fEmitColorScale;
    NiColor GetEmittanceColor() const {
        NiColor result(*pEmitColor);
        return result;
    }
};
struct NiAlphaProperty {
    char property[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
    bool alphaTest() const { return ((m_uFlags >> 9) & 1) != 0; }
};
extern __m128 DirectX_g_XMMask3;
extern __m128i DirectX_g_XMIdentityR3;
extern unsigned BSShaderManager_St_uiTextureTransformCurrentBuffer;

struct ShaderMatrix {
    __m128 row[4];
    ShaderMatrix &operator=(const ShaderMatrix &src) {
        src.store(*this);
        return *this;
    }
    void store(ShaderMatrix &dest) const {
        dest.row[0] = row[0];
        dest.row[1] = row[1];
        dest.row[2] = row[2];
        dest.row[3] = row[3];
    }
    ShaderMatrix transpose() const {
        ShaderMatrix result;
        __m128 a = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 b = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 c = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 d = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[0] = _mm_shuffle_ps(a, c, 0x88);
        result.row[1] = _mm_shuffle_ps(a, c, 0xdd);
        result.row[2] = _mm_shuffle_ps(b, d, 0x88);
        result.row[3] = _mm_shuffle_ps(b, d, 0xdd);
        return result;
    }
};
static inline ShaderMatrix matrix(const NiTransform &transform) {
    __m128 position = *reinterpret_cast<const __m128 *>(&transform.m_Translate);
    ShaderMatrix result;
    __m128 s = _mm_shuffle_ps(position, position, 255);
    __m128 translation = _mm_and_ps(position, DirectX_g_XMMask3);
    result.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(translation), DirectX_g_XMIdentityR3));
    result.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), s);
    result.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), s);
    result.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), s);
    return result;
}
class NiAVObject {
  public:
    char sceneData[0x70];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
};
class BSGeometry : public NiAVObject {
  public:
    char geometryState[0x30];
    NiAlphaProperty *alpha;
    BSLightingShaderProperty *shader;
    char renderingState[0x20];
};
class BSCuller {
  public:
    bool TestSingle(NiAVObject &aObject);
};
struct NiColorA {
    float r, g, b, a;
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    static NiColorA linear(const NiColorA &source) {
        NiColorA c(powf(source.r, 2.2f), powf(source.g, 2.2f), powf(source.b, 2.2f), source.a);
        return c;
    }
};
class BSInstanceGroup : public BSGeometry {
  public:
    struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    } kGeomArray;
    bool bLandscape;
    __declspec(align(16)) float kInstanceDataArray[5400];
    unsigned uiVisibleCount;
    bool CullInstances(BSCuller &arCuller);
};

// src: PC_PDB_2019 0x1428a1670
bool BSInstanceGroup::CullInstances(BSCuller &arCuller) {
    if (!bLandscape) {
        unsigned count = kGeomArray.size;
        uiVisibleCount = 0;
        if (count)
            for (unsigned i = 0; i < kGeomArray.size; ++i) {
                BSGeometry *geom = static_cast<BSGeometry **>(kGeomArray.data)[i];
                if (!geom)
                    continue;
                BSLightingShaderProperty *property = geom->shader;
                BSFadeNode *node = property->pFadeNode;
                unsigned opaque = property->GetFlag(26) > 0 ? 1.0f <= node->fCurrentDecalFade
                                                            : 1.0f <= node->fCurrentFade;
                if (!opaque || !arCuller.TestSingle(*geom))
                    continue;
                // Each instance keeps three rows per transform. The next field replaces the fourth.
                {
                    ShaderMatrix source;
                    source = matrix(geom->m_kWorld);
                    ShaderMatrix &output =
                        *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36]);
                    ShaderMatrix result;
                    result = source.transpose();
                    result.store(output);
                }
                {
                    ShaderMatrix source;
                    source = matrix(geom->m_kPreviousWorld);
                    ShaderMatrix &output =
                        *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36 + 12]);
                    ShaderMatrix result;
                    result = source.transpose();
                    result.store(output);
                }
                BSLightingShaderProperty *shader = geom->shader;
                BSLightingShaderMaterialBase *material = shader->pMaterial;
                float *uv = &kInstanceDataArray[uiVisibleCount * 36 + 24];
                uv[0] = material->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
                uv[1] = material->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
                uv[2] = material->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
                uv[3] = material->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
                float *surface = &kInstanceDataArray[uiVisibleCount * 36 + 28];
                surface[2] = material->fBackLightPower;
                surface[3] = material->fSubSurfaceLightRolloff;
                surface[0] = material->fSmoothness;
                surface[1] = (shader->GetFlag(0) > 0) ? material->fSpecularColorScale : 0.f;
                float *color = &kInstanceDataArray[uiVisibleCount * 36 + 32];
                color[0] = shader->GetEmittanceColor().r * shader->fEmitColorScale;
                color[1] = shader->GetEmittanceColor().g * shader->fEmitColorScale;
                color[2] = shader->GetEmittanceColor().b * shader->fEmitColorScale;
                color[3] = 1.f;
                NiColorA &emittance = *reinterpret_cast<NiColorA *>(color);
                emittance = NiColorA::linear(emittance);
                NiAlphaProperty *alpha = geom->alpha;
                if (alpha && alpha->alphaTest()) {
                    color[3] = alpha->m_ucAlphaTestRef * (1.f / 255.f) + 0.0039215293f;
                    if (alpha->m_ucAlphaTestRef == 4)
                        color[3] += 1.f / 255.f;
                }
                ++uiVisibleCount;
            }
    }
    return uiVisibleCount > 0;
}
}   // namespace ns_BSInstanceGroup_CullInstances_BSCuller
