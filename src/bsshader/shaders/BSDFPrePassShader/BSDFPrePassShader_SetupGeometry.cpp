#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
struct ID3D11Buffer;
struct ID3D11DomainShader;
struct ID3D11HullShader;
struct ID3D11PixelShader;
struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
struct ID3D11VertexShader;

enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

struct D3D11_VIEWPORT {
    float TopLeftX;
    float TopLeftY;
    float Width;
    float Height;
    float MinDepth;
    float MaxDepth;
};

struct ID3D11DeviceContext {
    virtual long __stdcall QueryInterface(const void* interfaceId, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** device) = 0;
    virtual long __stdcall GetPrivateData(const void* name, unsigned int* size, void* data) = 0;
    virtual long __stdcall SetPrivateData(const void* name, unsigned int size, const void* data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* name, const void* data) = 0;
    virtual void __stdcall VSSetConstantBuffers(unsigned int slot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
    virtual void __stdcall PSSetShaderResources(unsigned int slot, unsigned int count,
                                                ID3D11ShaderResourceView* const* views) = 0;
    virtual void __stdcall PSSetShader(ID3D11PixelShader* shader, void* const* instances, unsigned int count) = 0;
    virtual void __stdcall PSSetSamplers(unsigned int slot, unsigned int count, void* const* samplers) = 0;
    virtual void __stdcall VSSetShader(ID3D11VertexShader* shader, void* const* instances, unsigned int count) = 0;
    virtual void __stdcall DrawIndexed(unsigned int indexCount, unsigned int startIndex, int baseVertex) = 0;
    virtual void __stdcall Draw(unsigned int vertexCount, unsigned int startVertex) = 0;
    virtual long __stdcall Map(ID3D11Buffer* resource, unsigned int subresource, D3D11_MAP mapType,
                               unsigned int mapFlags, D3D11_MAPPED_SUBRESOURCE* mapped) = 0;
    virtual void __stdcall Unmap(ID3D11Buffer* resource, unsigned int subresource) = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion() = 0;
    virtual void __stdcall CopyResource() = 0;
    virtual void __stdcall UpdateSubresource() = 0;
    virtual void __stdcall CopyStructureCount() = 0;
    virtual void __stdcall ClearRenderTargetView() = 0;
    virtual void __stdcall ClearUnorderedAccessViewUint() = 0;
    virtual void __stdcall ClearUnorderedAccessViewFloat() = 0;
    virtual void __stdcall ClearDepthStencilView() = 0;
    virtual void __stdcall GenerateMips() = 0;
    virtual void __stdcall SetResourceMinLOD() = 0;
    virtual void __stdcall GetResourceMinLOD() = 0;
    virtual void __stdcall ResolveSubresource() = 0;
    virtual void __stdcall ExecuteCommandList() = 0;
    virtual void __stdcall HSSetShaderResources() = 0;
    virtual void __stdcall HSSetShader() = 0;
    virtual void __stdcall HSSetSamplers() = 0;
    virtual void __stdcall HSSetConstantBuffers(unsigned int slot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
    virtual void __stdcall DSSetShaderResources() = 0;
    virtual void __stdcall DSSetShader() = 0;
    virtual void __stdcall DSSetSamplers() = 0;
    virtual void __stdcall DSSetConstantBuffers(unsigned int slot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
};
#include <xmmintrin.h>
#include <emmintrin.h>

namespace DirectX {

typedef __m128 XMVECTOR;
typedef const XMVECTOR FXMVECTOR;

struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
    operator const float*() const { return f; }
};

struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
};

extern const __declspec(selectany) XMVECTORF32 g_XMOne = { 1.0f, 1.0f, 1.0f, 1.0f };
extern const __declspec(selectany) XMVECTORF32 g_XMIdentityR3 = { 0.0f, 0.0f, 0.0f, 1.0f };
extern const __declspec(selectany) XMVECTORI32 g_XMMask3 = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000 };
extern const __declspec(selectany) XMVECTORI32 g_XMMaskW = { 0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF };

struct __declspec(align(16)) XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(XMVECTOR row0, XMVECTOR row1, XMVECTOR row2, XMVECTOR row3)
    {
        r[0] = row0;
        r[1] = row1;
        r[2] = row2;
        r[3] = row3;
    }
    XMMATRIX& operator=(const XMMATRIX& other)
    {
        r[0] = other.r[0];
        r[1] = other.r[1];
        r[2] = other.r[2];
        r[3] = other.r[3];
        return *this;
    }
};
typedef const XMMATRIX& CXMMATRIX;

inline XMVECTOR XMVectorSplatX(XMVECTOR value) { return _mm_shuffle_ps(value, value, _MM_SHUFFLE(0, 0, 0, 0)); }
inline XMVECTOR XMVectorSplatY(XMVECTOR value) { return _mm_shuffle_ps(value, value, _MM_SHUFFLE(1, 1, 1, 1)); }
inline XMVECTOR XMVectorSplatZ(XMVECTOR value) { return _mm_shuffle_ps(value, value, _MM_SHUFFLE(2, 2, 2, 2)); }
inline XMVECTOR XMVectorSplatW(XMVECTOR value) { return _mm_shuffle_ps(value, value, _MM_SHUFFLE(3, 3, 3, 3)); }
inline float XMVectorGetX(XMVECTOR value) { return _mm_cvtss_f32(value); }
inline XMVECTOR XMVectorAdd(XMVECTOR left, XMVECTOR right) { return _mm_add_ps(left, right); }
inline XMVECTOR XMVectorSubtract(XMVECTOR left, XMVECTOR right) { return _mm_sub_ps(left, right); }
inline XMVECTOR XMVectorMultiply(XMVECTOR left, XMVECTOR right) { return _mm_mul_ps(left, right); }
inline XMVECTOR XMVectorNegate(XMVECTOR value) { return _mm_sub_ps(_mm_setzero_ps(), value); }
inline XMVECTOR XMVectorReciprocal(XMVECTOR value) { return _mm_div_ps(g_XMOne, value); }
inline XMVECTOR XMVectorAndInt(XMVECTOR left, XMVECTOR right) { return _mm_and_ps(left, right); }
inline XMVECTOR XMVectorOrInt(XMVECTOR left, XMVECTOR right)
{
    return _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(left), _mm_castps_si128(right)));
}
inline XMVECTOR XMVector3Dot(XMVECTOR left, XMVECTOR right)
{
    XMVECTOR dot = _mm_mul_ps(left, right);
    XMVECTOR other = _mm_shuffle_ps(dot, dot, _MM_SHUFFLE(2, 1, 2, 1));
    dot = _mm_add_ss(dot, other);
    other = _mm_shuffle_ps(other, other, _MM_SHUFFLE(1, 1, 1, 1));
    dot = _mm_add_ss(dot, other);
    return _mm_shuffle_ps(dot, dot, _MM_SHUFFLE(0, 0, 0, 0));
}
inline XMMATRIX XMMatrixTranspose(CXMMATRIX matrix)
{
    const XMVECTOR low01 = _mm_shuffle_ps(matrix.r[0], matrix.r[1], _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR high01 = _mm_shuffle_ps(matrix.r[0], matrix.r[1], _MM_SHUFFLE(3, 2, 3, 2));
    const XMVECTOR low23 = _mm_shuffle_ps(matrix.r[2], matrix.r[3], _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR high23 = _mm_shuffle_ps(matrix.r[2], matrix.r[3], _MM_SHUFFLE(3, 2, 3, 2));
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(low01, low23, _MM_SHUFFLE(2, 0, 2, 0));
    result.r[1] = _mm_shuffle_ps(low01, low23, _MM_SHUFFLE(3, 1, 3, 1));
    result.r[2] = _mm_shuffle_ps(high01, high23, _MM_SHUFFLE(2, 0, 2, 0));
    result.r[3] = _mm_shuffle_ps(high01, high23, _MM_SHUFFLE(3, 1, 3, 1));
    return result;
}
} // namespace DirectX

using namespace DirectX;

// src: PC_PDB_2019 0x14064bb00
// @f4-second-body 0x14064bb00
XMMATRIX DirectX_XMMatrixMultiplyTranspose(CXMMATRIX left, CXMMATRIX right)
{
    XMVECTOR w;
    XMVECTOR x;
    XMVECTOR y;
    XMVECTOR z;
    w = left.r[0];
    x = XMVectorSplatX(w);
    y = XMVectorSplatY(w);
    z = XMVectorSplatZ(w);
    w = XMVectorSplatW(w);
    x = _mm_mul_ps(x, right.r[0]);
    y = _mm_mul_ps(y, right.r[1]);
    z = _mm_mul_ps(z, right.r[2]);
    w = _mm_mul_ps(w, right.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    x = _mm_add_ps(x, y);
    const XMVECTOR row0 = x;
    w = left.r[1];
    x = XMVectorSplatX(w);
    y = XMVectorSplatY(w);
    z = XMVectorSplatZ(w);
    w = XMVectorSplatW(w);
    x = _mm_mul_ps(x, right.r[0]);
    y = _mm_mul_ps(y, right.r[1]);
    z = _mm_mul_ps(z, right.r[2]);
    w = _mm_mul_ps(w, right.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    x = _mm_add_ps(x, y);
    const XMVECTOR row1 = x;
    w = left.r[2];
    x = XMVectorSplatX(w);
    y = XMVectorSplatY(w);
    z = XMVectorSplatZ(w);
    w = XMVectorSplatW(w);
    x = _mm_mul_ps(x, right.r[0]);
    y = _mm_mul_ps(y, right.r[1]);
    z = _mm_mul_ps(z, right.r[2]);
    w = _mm_mul_ps(w, right.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    x = _mm_add_ps(x, y);
    const XMVECTOR row2 = x;
    w = left.r[3];
    x = XMVectorSplatX(w);
    y = XMVectorSplatY(w);
    z = XMVectorSplatZ(w);
    w = XMVectorSplatW(w);
    x = _mm_mul_ps(x, right.r[0]);
    y = _mm_mul_ps(y, right.r[1]);
    z = _mm_mul_ps(z, right.r[2]);
    w = _mm_mul_ps(w, right.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    x = _mm_add_ps(x, y);
    const XMVECTOR row3 = x;
    const XMVECTOR low01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR high01 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(3, 2, 3, 2));
    const XMVECTOR low23 = _mm_shuffle_ps(row2, row3, _MM_SHUFFLE(1, 0, 1, 0));
    const XMVECTOR high23 = _mm_shuffle_ps(row2, row3, _MM_SHUFFLE(3, 2, 3, 2));
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(low01, low23, _MM_SHUFFLE(2, 0, 2, 0));
    result.r[1] = _mm_shuffle_ps(low01, low23, _MM_SHUFFLE(3, 1, 3, 1));
    result.r[2] = _mm_shuffle_ps(high01, high23, _MM_SHUFFLE(2, 0, 2, 0));
    result.r[3] = _mm_shuffle_ps(high01, high23, _MM_SHUFFLE(3, 1, 3, 1));
    return result;
}

#include <float.h>
#include <math.h>

// Short field names, stand-in types and inline helper names are ours unless identified by the symbols.
// These layouts describe the members used by the geometry pass.
struct NiColor {
    float red, green, blue;
};
struct NiBound {
    NiPoint3 center;
    float radius;
};
struct BSMergeInstancedTriShape;
struct BSLeafAnimNode;
class NiCollisionObject;
struct NiAVObject {
    virtual ~NiAVObject();
    virtual void Vfn01(); virtual void Vfn02(); virtual void Vfn03(); virtual void Vfn04(); virtual void Vfn05(); virtual void Vfn06();
    virtual void Vfn07(); virtual void Vfn08(); virtual void Vfn09(); virtual void Vfn10(); virtual void Vfn11(); virtual void Vfn12();
    virtual void Vfn13(); virtual void Vfn14(); virtual void Vfn15(); virtual void Vfn16(); virtual void Vfn17(); virtual void Vfn18();
    virtual void Vfn19(); virtual void Vfn20(); virtual void Vfn21(); virtual void Vfn22(); virtual void Vfn23(); virtual void Vfn24();
    virtual void Vfn25(); virtual void Vfn26(); virtual void Vfn27(); virtual void Vfn28(); virtual void Vfn29(); virtual void Vfn30();
    virtual void Vfn31(); virtual void Vfn32(); virtual void Vfn33(); virtual void Vfn34(); virtual void Vfn35(); virtual void Vfn36();
    virtual void Vfn37(); virtual void Vfn38(); virtual void Vfn39(); virtual void Vfn40(); virtual void Vfn41(); virtual void Vfn42();
    virtual void Vfn43(); virtual void Vfn44(); virtual void Vfn45(); virtual void Vfn46(); virtual void Vfn47(); virtual void Vfn48();
    virtual void Vfn49(); virtual void Vfn50(); virtual void Vfn51(); virtual void Vfn52(); virtual void Vfn53(); virtual void Vfn54();
    virtual void Vfn55(); virtual void Vfn56(); virtual void Vfn57(); virtual void Vfn58(); virtual void Vfn59(); virtual void Vfn60();
    virtual void Vfn61(); virtual void Vfn62();
    virtual BSMergeInstancedTriShape *IsMergeInstancedTriShape();   // slot 63
    virtual void Vfn64(); virtual void Vfn65(); virtual void Vfn66(); virtual void Vfn67();
    virtual BSLeafAnimNode *IsLeafAnimNode();                       // slot 68
    unsigned refCount;
    void *name, *controllers, *extra, *parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collision;
    uint64_t flags;
    void *userData;
    float fFadeAmount;
    unsigned char multType, meshLOD, currentLOD, previousLOD;
};
struct NiColorA {
    float x, y, z, w;
};
struct Point2 {
    float x, y;
    Point2 operator-(const Point2& v) const {
        Point2 r = *this;
        r.x -= v.x;
        r.y -= v.y;
        return r;
    }
    Point2 operator+(const Point2& v) const {
        Point2 r = *this;
        r.x += v.x;
        r.y += v.y;
        return r;
    }
    Point2 operator*(float f) const {
        Point2 r = *this;
        r.x *= f;
        r.y *= f;
        return r;
    }
};
namespace BSGraphics {
class ByteBuffer;
class StructuredBuffer;

class Texture {
public:
    ID3D11ShaderResourceView *view;
    ID3D11Texture2D *texture;
    ID3D11UnorderedAccessView *unorderedView;
    void *pStreamData, *pRequestEventToWait;
    uint64_t header;
    unsigned PendingRequests, uiRefCount, uiCreationFrame;
    uint8_t minLOD;
};
}

// Layouts from PC_PDB_2019. Children and SceneList are local names for the array layouts.
struct NiNode : NiAVObject {
    struct Children {
        void* vtable;
        NiPointer<NiAVObject>* m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    } m_kChildren;
    unsigned DirtyState;
    float fMeshLODFadeAmount;
};
struct SceneList {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};
class ShadowSceneNode : public NiNode {
public:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned uiVisibleNonShadowLights, uiVisibleShadowLights, uiVisibleAmbientLights;
    SceneList lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    SceneList DecalList;
    BSNonReentrantSpinLock DecalListLock;
    class BSLight *pSunLight, *pCloudSunLight;
    class BSShadowDirectionalLight* pSunShadowLight;
    BSLight* pLocalSunLight;
    NiPoint3 AverageLightPos;
    unsigned char cSceneGraphIndex;
    bool bDisableLightUpdate, bWireframe, bOpaqueWireframe, bAlwaysUpdateLights;
    class BSFogProperty* spFog;
    class BSPortalGraph* pBSPortalGraph;
    SceneList lShadowLightAccum;
    unsigned ui1stPersonShadowMask;
    float kPrevViewProjTransform[2][4][4];
    NiPoint3 kPrevViewTranslate[2];
    unsigned uiPrevTransformIndex;
    float fWorldWetnessLevel, fWorldRainLevel;
    NiPoint3 kLightingOffset, kEyePosition;
    bool bAllowLightRemoveQueues;
    NiPointer<NiTexture> spWetnessEnvMap;
    float fWindMagnitude;
};

static_assert(offsetof(ShadowSceneNode, fWorldWetnessLevel) == 0x2f8 &&
              offsetof(ShadowSceneNode, spWetnessEnvMap) == 0x320 && sizeof(ShadowSceneNode) == 0x330,
              "Wetness parameters");
class NiTexture {
public:
    void *vtable;
    unsigned refCount;
    const char *name;
    unsigned flags;
    NiTexture *previous, *next;
    void *stream;
    BSGraphics::Texture* rendererTexture;
};
struct BSEffectShaderData {
    uint64_t refCount;
    void *nodeFilter;
    NiTexture *shaderTexture, *paletteTexture, *blockOutTexture;
    unsigned clampMode;
    NiColorA fillColor, rimColor;
    float fillScale, fillAlpha, rimAlpha, uOffset, vOffset, uScale, vScale, edgeExponent, boundDiameter;
    unsigned srcBlend, destBlend, zTestFunc;
    uint8_t alphaTestRef;
};
class NiAlphaProperty {
public:
    void *vtable;
    unsigned refCount;
    const char *name;
    void *controllers, *extraData;
    uint16_t flags;
    uint8_t alphaTestRef;
};
struct BSLightingShaderMaterialBase;

struct BSShaderMaterial {
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial *Create() = 0;
    virtual void CopyMembers(const BSShaderMaterial *) = 0;
    virtual unsigned ComputeCRC32(unsigned, bool) = 0;
    virtual BSShaderMaterial *GetDefault() = 0;
    virtual unsigned GetFeature() = 0;
    uint32_t refCount;
    Point2 texCoordOffset[2], texCoordScale[2];
    unsigned hashKey, uniqueCode;
};
class BSTextureSet;
struct BSLightingShaderMaterialBase : BSShaderMaterial {
    NiColor specularColor;
    NiTexture *diffuse, *normal, *rim, *smoothnessSpecMask, *lookup;
    unsigned clampMode;
    BSTextureSet* textureSet;
    float materialAlpha, refractionPower, smoothness, specularColorScale, fresnelPower;
    float wetSpecScale, wetPowerScale, wetSpecMin, wetEnvMapScale, wetFresnelPower, wetMetalness;
    float subsurfaceRolloff, rimLightPower, backLightPower, lookupScale;
    BSNonReentrantSpinLock loadTextureSetLock;
};

struct BSLightingShaderMaterialGlowmap : BSLightingShaderMaterialBase {
    NiTexture* glowTexture;
};
struct BSLightingShaderMaterialEnvmap : BSLightingShaderMaterialBase {
    NiTexture *envMap, *envMask;
    float envMapScale;
    uint8_t maskControl, specControl;
};
struct BSLightingShaderMaterialSkinTint : BSLightingShaderMaterialBase {
    NiColorA tint;
};
struct BSLightingShaderMaterialLandscape : BSLightingShaderMaterialBase {
    bool useScreenSpaceReflections[3];
    float specScale[3], specPower[3], specMin[3], envMapScale[3], fresnelPower[3], metalness[3];
    unsigned layerCount;
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3], spLandscapeNormalTexture[3], spLandscapeSmoothSpecTexture[3];
    NiTexture *layerTexture;
    NiPointer<NiTexture> spLandscapeNoiseTexture, spLandscapeDetailNormalTexture;
    Point2 tileParams;
};
struct BSFadeNode : NiAVObject {
    void *childrenVtable, *children;
    uint64_t childrenCounts;
    unsigned dirtyState;
    float meshLODFade;
    struct GeometryArray {
        BSTArrayHeapAllocator heap;
        BSTArrayBase count;
    };
    struct PropertyLightData {
        unsigned lightListFence, shadowAccumFlags, lightListChanged;
        GeometryArray lightList;
    } lightData;
    GeometryArray geometries, mergedBounds;
    float nearDistSqr, farDistSqr, currentFade, decalFade, boundRadius, timeSinceUpdate;
    int frameCounter;
    float previousMaxA, currentShaderLOD, previousShaderLOD;
};
struct NiRTTI {
    const char *name;
    const NiRTTI *base;
};
class BSShaderProperty {
public:
    enum Flag : uint64_t {
        Specular = 1ull,
        EnvironmentMap = 1ull << 7,
        MultiTextureLandscape = 1ull << 14,
        DepthWrite = 1ull << 32,
        TwoSided = 1ull << 36,
        UniformScale = 1ull << 43,
        LandscapeBlend = 1ull << 46,
        WeaponBlood = 1ull << 49,
        InvertedFadePattern = 1ull << 58
    };
    virtual ~BSShaderProperty();
    virtual void DeleteThis() = 0;
    virtual const NiRTTI *GetRTTI() const = 0;
    bool GetFlag(uint64_t flag) const { return (flags & flag) > 0; }
    unsigned refCount;
    const char *name;
    void *controllers, *extraData;
    float alpha;
    int lastRenderPassState;
    uint64_t flags;
    void *renderPass, *debugPass;
    BSFadeNode *fadeNode;
    BSEffectShaderData *effectData;
    BSLightingShaderMaterialBase *material;
    unsigned lastAccumTime;
    float lodFade;
    BSNonReentrantSpinLock clearPassLock;
};
struct BSLightingShaderProperty : BSShaderProperty {
    NiColorA projectedUVParams, projectedUVColor;
    void *depthPasses[3], *depthPass, *forwardPass;
    NiColor *emitColor;
    const char *rootName;
    float emitColorScale, forcedDarkness, specularLODFade, envmapLODFade;
    unsigned baseTechnique, clearBufferCount;
    uint16_t debugTintIndex, stencilRef;
    NiColor Emittance() const { return *emitColor; }
};
struct BSLeafAnimNode : BSFadeNode {
    float GetAdjustedAmplitude() const;
    float distanceSquared, animationScale, animationFactor, fRunningTime, previousWindTime;
};
struct BSGrassShaderProperty : BSLightingShaderProperty {
    BSFixedString TextureFilename;
    unsigned TextureClampMode;
    float windScale, windTime;
};
namespace BSSkin {
struct Instance {
    void *vtable;
    uint32_t refCount;
    struct BoneArray {
        BSTArrayHeapAllocator storage;
        BSTArrayBase count;
    };
    BoneArray bones, rawBones;
    void *boneData;
    NiAVObject *rootNode;
    NiPoint3A* pScaleA;
    BSSpinLock ProcessingBonesLock;
    NiTransform transform;
};
} // namespace BSSkin
struct BSMergeInstancedTriShape;
struct GeometryStreams {
    uint64_t vertexDesc;
    void *vertexBuffer, *indexBuffer;
};
struct BSGeometry : NiAVObject {
    XMVECTOR modelBound;
    NiAlphaProperty *alphaProperty;
    BSLightingShaderProperty *shaderProperty;
    BSSkin::Instance *skinInstance;
    GeometryStreams *rendererData;
    uint64_t vertexDesc;
    uint8_t type, registered;
};
struct BSTriShape : BSGeometry {
    unsigned TriangleCount;
    uint16_t VertexCount;
};
struct BSMergeInstancedTriShape : BSTriShape {
    unsigned int GetStartIndex(unsigned int lod) const;
    BSGraphics::StructuredBuffer* pShapeDataBuffer;
    BSGraphics::ByteBuffer* pLookupTableBuffer;
    unsigned pVertexShaderConstants[8];
};
struct BSCombinedTriShape : BSTriShape {
    struct CombinedData {
        float WorldData[24];
        float CubeMapIndex;
    };
    void* pTextureFileNames[5];
    void* pStaticTextures[5];
    SceneList WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer *pDynamicData, *pMaterialData;
    void* pLocalMaterialData;
    unsigned uiNumObjects, uiMaterialSize;
    SceneList EnvMapArray;
};
class BSShader;

class BSInstanceGroupPass;
class BSRenderPass {
  public:
    NiAlphaProperty* GetAlphaProperty() const;

    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    void** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint, ucExtraParam, ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};
struct TechniqueMap {
    uint64_t unk00;
    unsigned unk08, capacity, freeCount, freeIndex;
    void *sentinel;
    uint64_t allocatorState;
    void *entries;
};
class BSShader {
  public:
    virtual ~BSShader();
    virtual void DeleteThis() = 0;
    virtual bool SetupTechnique(unsigned) = 0;
    virtual void RestoreTechnique(unsigned) = 0;
    virtual void SetupMaterial(const void *) = 0;
    virtual void RestoreMaterial(const void *) = 0;
    virtual void SetupMaterialSecondary(const void *) = 0;
    virtual void SetupGeometry(BSRenderPass *) = 0;
    void SetupGeometryAlphaBlending(const NiAlphaProperty* alpha, BSShaderProperty* property);
    uint32_t refCount;
    void *reloadInterface;
    int shaderType;
    TechniqueMap vertexShaders, hullShaders, domainShaders, pixelShaders, computeShaders;
    const char *fxpFilename;
};
class BSDFPrePassShader : public BSShader {
  public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
};
namespace BSGraphics {
enum ConstantGroupLevel { kGeometryConstants = 2 };
enum TextureAddressMode { kPrePassTextureAddress = 3 };
enum TextureFilterMode { kPointFilter = 0, kLinearFilter = 1 };

class ConstantGroup {
public:
    ID3D11Buffer *buffer;
    float *data;
    bool cpuWorkBuffer;
    void Map();
};
class PixelShader {
public:
    uint32_t id;
    ID3D11PixelShader *shader;
    ConstantGroup groups[3];
    unsigned char offsets[32];
};
class VertexShader {
public:
    uint32_t id;
    ID3D11VertexShader *shader;
    uint32_t byteCodeSize;
    ConstantGroup groups[3];
    uint64_t shaderDesc;
    unsigned char offsets[32];
};
}

using namespace BSGraphics;

struct RendererShadowState {
    uint32_t stateFlags, vsResourceBits, vsSamplerBits, dsResourceBits, dsSamplerBits;
    uint32_t psResourceBits, psSamplerBits, csResourceBits, csSamplerBits, csUAVBits;
    bool readOnlyDepth, readOnlyStencil, usesIndexBuffer;
    int targets[8], depthStencil, depthSlice, cubeTarget, cubeView;
    int setTargetMode[8], setDepthMode, setCubeMode, currentTarget, currentDepth, currentCube;
    D3D11_VIEWPORT viewport;
    uint32_t depthMode, stencilMode, extraMode, stencilRef, fillMode, cullMode, biasMode, scissorMode;
    uint32_t blendMode, alphaToCoverage, writeMode;
    bool alphaTest;
    float alphaTestRef;
    unsigned vsAddress[16], vsFilter[16];
    void *vsTexture[16];
    unsigned vsMinLOD[16], dsAddress[16], dsFilter[16];
    void *dsTexture[16];
    unsigned dsMinLOD[16], psAddress[16], psFilter[16];
    void *psTexture[16];
    unsigned psMinLOD[16], csAddress[16], csFilter[16];
    void *csTexture[16];
    unsigned csMinLOD[16];
    void *csUAV[8], *vsBuffers[3], *psBuffers[3], *dsBuffers[3], *hsBuffers[3];
    uint64_t vertexDesc;
    void *currentVS, *currentDS, *currentHS, *currentPS;
    uint32_t topology;
    XMVECTOR posAdjust, previousPosAdjust;
    float viewPort[4], viewDepthRange[2];
    XMVECTOR viewUp, viewRight, viewDir;
    XMMATRIX view, projection, viewProjection;
};

namespace BSGraphics {
class Context {
public:
    ConstantGroup& GetConstantBuffer(VertexShader* shader, ConstantGroupLevel level);
    ConstantGroup& GetConstantBuffer(PixelShader* shader, ConstantGroupLevel level);

    ID3D11DeviceContext *deferredContext;
    ID3D11Buffer *shaderConstantBuffers[541];
    ID3D11Buffer *vsTechnique[20], *vsMaterial[10], *vsGeometry[28];
    ID3D11Buffer *hsTechnique[20], *hsMaterial[10], *hsGeometry[20];
    ID3D11Buffer *dsTechnique[20], *dsMaterial[10], *dsGeometry[20];
    ID3D11Buffer *psTechnique[36], *psMaterial[20], *psGeometry[40];
    ID3D11Buffer *csTechnique[20], *csMaterial[20], *csGeometry[34];
    ID3D11Buffer *alphaTest, *perFrame, *compute, *instanceTransform;
    ConstantGroup misc;
    RendererShadowState shadowState;
};
static_assert(offsetof(Context, shadowState) == 0x1b70, "Graphics context layout");

class HullShader {
public:
    unsigned id;
    ID3D11HullShader *shader;
    unsigned byteCodeSize;
    ConstantGroup groups[3];
    uint64_t shaderDesc;
    uint8_t offsets[32];
};
class DomainShader {
public:
    unsigned id;
    ID3D11DomainShader *shader;
    unsigned byteCodeSize;
    ConstantGroup groups[3];
    uint64_t shaderDesc;
    uint8_t offsets[32];
};

class Renderer {
public:
    ConstantGroup* GetShaderConstantGroup(HullShader* shader, ConstantGroupLevel level);
    ConstantGroup* GetShaderConstantGroup(DomainShader* shader, ConstantGroupLevel level);
    void VSSetBufferSR(unsigned int slot, ByteBuffer* buffer);
    void VSSetStructuredBufferSR(unsigned int slot, StructuredBuffer* buffer);
    void SetTexture(unsigned int slot, Texture* texture);
    void SetTextureMode(unsigned int slot, TextureAddressMode address, TextureFilterMode filter);
    void FlushConstantGroup(ConstantGroup* vs, ConstantGroup* ps);
    void ApplyConstantGroupVSPS(ConstantGroup* vs, ConstantGroup* ps, ConstantGroupLevel level);
};

void CheckCurrentThread();
}

namespace BSDFCompositeShaderEnvmapAccumulator {
unsigned int AssignUsedTexture(BSGraphics::Texture* texture);
}

static_assert(sizeof(BSShader) == 0x118 && offsetof(BSRenderPass, ucLODMode) == 0x4e, "Pass and shader");
static_assert(sizeof(BSRenderPass) == 88 && sizeof(BSDFPrePassShader) == 288, "Prepass interface");
static_assert(sizeof(BSShaderProperty) == 0x70, "shader property");
static_assert(offsetof(BSShaderMaterial, uniqueCode) == 0x30 &&
                  offsetof(BSLightingShaderMaterialBase, wetSpecScale) == 0x94 &&
                  offsetof(BSLightingShaderMaterialBase, wetMetalness) == 0xa8,
              "wetness");
static_assert(offsetof(BSSkin::Instance, transform) == 0x60 &&
                  offsetof(BSLeafAnimNode, previousWindTime) == 0x1d0,
              "skin and wind node");
static_assert(offsetof(BSGeometry, skinInstance) == 0x140 &&
                  offsetof(BSMergeInstancedTriShape, pVertexShaderConstants) == 0x180,
              "geometry");
static_assert(offsetof(BSCombinedTriShape, pCombinedData) == 0x1d8 &&
                  offsetof(BSCombinedTriShape, uiNumObjects) == 0x1f8 && sizeof(BSCombinedTriShape::CombinedData) == 0x64,
              "palette");
static_assert(offsetof(BSFadeNode, meshLODFade) == 0x13c && offsetof(BSFadeNode, currentFade) == 0x1a0,
              "fade node");
static_assert(offsetof(BSLightingShaderProperty, stencilRef) == 0xe2 &&
                  offsetof(BSLightingShaderProperty, emitColor) == 0xb8,
              "property");
static_assert(offsetof(BSGrassShaderProperty, windScale) == 0xf4 &&
                  sizeof(BSLightingShaderMaterialBase) == 0xc0,
              "wind and material");
static_assert(offsetof(BSLightingShaderMaterialLandscape, metalness) == 0x100 &&
                  offsetof(BSLightingShaderMaterialLandscape, tileParams) == 0x170,
              "layers");
static_assert(offsetof(BSEffectShaderData, alphaTestRef) == 0x7c && offsetof(NiAlphaProperty, flags) == 0x28,
              "alpha");
static_assert(offsetof(RendererShadowState, view) == 0x720 &&
                  offsetof(RendererShadowState, psAddress) == 0x360,
              "renderer");
static_assert(offsetof(HullShader, offsets) == 0x68 && offsetof(DomainShader, offsets) == 0x68 &&
                  offsetof(VertexShader, offsets) == 0x68 && offsetof(PixelShader, offsets) == 0x58,
              "programs");

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern VertexShader *BSShader_pCurrentVertexShader;
extern HullShader *BSShader_pCurrentHullShader;
extern DomainShader *BSShader_pCurrentDomainShader;
extern PixelShader *BSShader_pCurrentPixelShader;
extern XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp, BSShaderManager_xmPipBoyWorldView;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];
extern Renderer BSGraphics_gRenderer;
extern NiRTTI BSGrassShaderProperty_ms_RTTI;
extern ShadowSceneNode* BSShaderManager_St;
extern BSFadeNode *BSFadeNode_spNullFadeNode;
extern NiAVObject *BSShaderManager_spCamera;
extern NiPointer<NiTexture> spBoneTintingMaskTexture, spBoneTintingScanTexture;
extern NiTexture* BSGraphics_gState_pDefaultTextureDissolvePattern_m_pObject;
extern NiColorA BSShaderManager_actorVegetationCollisionsS[4], BSGrassShaderProperty_fGrassFadeParameters, NiColorA_BLACK;
extern const NiPoint3 NiPoint3_UNIT_X; // UNIT_X
extern const NiPoint3 NiPoint3_UNIT_Y; // UNIT_Y
extern float BSShaderManager_St_fBoneTintingTiming, fCharGenBoneTintScanTime_uValue_str, fTessFactorMinDistanceScale_uValue_str, fTessFactorMaxDistanceScale_uValue_str, BSShaderManager_fWindAngle, BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_St_fLeafAnimDampenDistStartSPU, BSShaderManager_St_fLeafAnimDampenDistEndSPU, BSShaderManager_fWindMinSpeed, BSShaderManager_fWindMaxSpeed, BSShaderManager_fWindFrequency;
extern float BSShaderManager_St_kfGriddArrayLerpStart, BSShaderManager_St_fLandLOFadeSeconds, fLODLandSpecPower_uValue_str, fLODLandSpecScale_uValue_str;

extern Point2 BSShaderManager_St_kGridArrayCenter_x, BSShaderManager_St_kOldGridArrayCenter_x;
extern bool BSShaderManager_St_bLODFadeInProgress;
extern BSFixedString BSDismember_BSShaderDismembermentExtraData_sTag;
// The local strBoneTintingED, its guard and its exit destructor.
extern BSFixedString strBoneTintingED_BSDFPrePassShader;
extern unsigned S19_BSDFPrePassShader;
extern void atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED();
extern void *NiObjectNET_GetExtraData(BSGeometry *, const BSFixedString &);
extern void BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(Renderer*, unsigned int, void*);
extern void BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(Renderer*, unsigned int, void*);

// The current shadow state: the thread's own context when it has one, else the main one.
__forceinline RendererShadowState* ShadowState() {
    Context* context = BSGraphics_pCurContext;
    return context ? &context->shadowState : &BSGraphics_pDefaultContext->shadowState;
}

// Maps a shader's geometry constant group for writing.
template <class Shader> __forceinline ConstantGroup* MapGeometryGroup(Shader* shader) {
    CheckCurrentThread();
    ConstantGroup* group = &BSGraphics_pCurContext->GetConstantBuffer(shader, kGeometryConstants);
    if (group->buffer) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        BSGraphics_pContext->Map(group->buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        group->data = static_cast<float*>(mapped.pData);
    }
    return group;
}

inline void UnmapGroup(ConstantGroup* group) {
    CheckCurrentThread();
    if (group->buffer)
        BSGraphics_pContext->Unmap(group->buffer, 0);
}

inline Texture* TextureData(NiTexture* texture) { return texture ? texture->rendererTexture : nullptr; }

// A shader constant the current shader does not use has the offset 0xff.
struct ConstantSlot {
    ConstantGroup* group;
    uint8_t offset;
    ConstantSlot(ConstantGroup* buffer, uint8_t location) : group(buffer), offset(location) {}
    operator bool() const { return offset != 255; }
    float* Data() const { return group->data + offset; }
};

// A shader constant in the mapped group, or the scratch block when the shader does not use it.
inline float* VS(ConstantGroup* group, unsigned slot) {
    uint8_t offset = BSShader_pCurrentVertexShader->offsets[slot];
    return offset != 255 ? group->data + offset : reinterpret_cast<float*>(&BSGraphics_Renderer_GetShaderConstantPointer_tmp);
}
inline float* PS(ConstantGroup* group, unsigned slot) {
    uint8_t offset = BSShader_pCurrentPixelShader->offsets[slot];
    return offset != 255 ? group->data + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

// The composite shader's one-based index of an environment map, zero when it has none.
inline void GetEnvironmentIndex(Texture* texture, float& index) {
    if (texture) {
        const unsigned int slot = BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture(texture);
        if (slot < 255) {
            index = static_cast<float>(slot) + 1.0f;
            return;
        }
    }
    index = 0.0f;
}

// Copies one register (four values) of the merged shape's constants.
inline void CopyRegisterConstants(unsigned* dest, const unsigned* source, unsigned first, unsigned last) {
    for (unsigned i = first; i < last; ++i) {
        if (i >= first + 4)
            break;
        dest[i - first] = source[i];
    }
}

inline void Write4(float* out, const NiColorA& value) {
    out[0] = value.x;
    out[1] = value.y;
    out[2] = value.z;
    out[3] = value.w;
}

inline void Write3(float* out, const NiPoint3& value) {
    out[0] = value.x;
    out[1] = value.y;
    out[2] = value.z;
}

// Q14: read the rotation rows and the translate/scale vector through aligned vector references.
inline const XMVECTOR& RotationRow(const NiTransform& transform, unsigned row) {
    return *reinterpret_cast<const XMVECTOR*>(transform.m_Rotate.m_pEntry[row].m_pt);
}
inline const XMVECTOR& PositionScale(const NiTransform& transform) {
    return *reinterpret_cast<const XMVECTOR*>(&transform.m_Translate.x);
}
// PC_PDB_2019 identifies this conversion as BSShaderUtil::GetXMFromNiNoAdjust.
__forceinline XMMATRIX GetXMFromNi(const NiTransform& transform) {
    XMMATRIX world;
    const XMVECTOR& position = PositionScale(transform);
    const XMVECTOR scale = XMVectorSplatW(position);
    world.r[0] = XMVectorMultiply(RotationRow(transform, 0), scale);
    world.r[1] = XMVectorMultiply(RotationRow(transform, 1), scale);
    world.r[2] = XMVectorMultiply(RotationRow(transform, 2), scale);
    world.r[3] = XMVectorOrInt(XMVectorAndInt(position, g_XMMask3), g_XMIdentityR3);
    return world;
}

// A point with its w set.
inline XMVECTOR SetW(FXMVECTOR vector, FXMVECTOR w) {
    XMVECTOR result = _mm_shuffle_ps(vector, vector, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, w);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

// The object-to-world matrix with its translation relative to the camera.
__forceinline XMMATRIX ObjectMatrix(const NiTransform& transform, FXMVECTOR translate, FXMVECTOR origin) {
    const XMVECTOR scale = XMVectorSplatW(translate);
    return XMMATRIX(XMVectorMultiply(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), scale),
                    XMVectorMultiply(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), scale),
                    XMVectorMultiply(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), scale),
                    SetW(XMVectorSubtract(translate, origin), g_XMOne));
}

// A vector turned by the matrix rows.
__forceinline XMVECTOR Rotate(const NiMatrix3& matrix, FXMVECTOR v) {
    const XMVECTOR sx = XMVectorSplatX(v);
    const XMVECTOR sy = XMVectorSplatY(v);
    const XMVECTOR sz = XMVectorSplatZ(v);
    const XMVECTOR row0 = _mm_load_ps(matrix.m_pEntry[0].m_pt);
    const XMVECTOR row1 = _mm_load_ps(matrix.m_pEntry[1].m_pt);
    const XMVECTOR row2 = _mm_load_ps(matrix.m_pEntry[2].m_pt);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(sx, row0), _mm_mul_ps(sy, row1)), _mm_mul_ps(sz, row2));
}

// The product of two scaled transforms.
// Q14: group four rows and interleave reads with products. Load row zero before translation.
// Q14: stage the first X and Y splats as a pair and splat Z in the product.
__forceinline NiTransform NiTransform::operator*(const NiTransform& xform) const {
    struct {
        __m128 r0, r1, r2, r3;
    } kRows;
    const __m128 mEntry2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    const __m128 aEntry0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    NiTransform result;
    const __m128 mEntry0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const __m128 mTranslate = _mm_load_ps(&m_Translate.x);
    const __m128 mEntry1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const __m128 aEntry1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    struct {
        XMVECTOR x, y;
    } splat;
    splat.x = XMVectorSplatX(aEntry0);
    splat.y = XMVectorSplatY(aEntry0);
    kRows.r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, splat.y), _mm_mul_ps(mEntry0, splat.x)),
                          _mm_mul_ps(mEntry2, XMVectorSplatZ(aEntry0)));
    const __m128 aEntry2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
    kRows.r1 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(mEntry1, XMVectorSplatY(aEntry1)), _mm_mul_ps(mEntry0, XMVectorSplatX(aEntry1))),
        _mm_mul_ps(mEntry2, XMVectorSplatZ(aEntry1)));
    const __m128 aTranslate = _mm_load_ps(&xform.m_Translate.x);
    kRows.r2 = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(mEntry1, XMVectorSplatY(aEntry2)), _mm_mul_ps(mEntry0, XMVectorSplatX(aEntry2))),
        _mm_mul_ps(mEntry2, XMVectorSplatZ(aEntry2)));
    kRows.r3 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, XMVectorSplatY(aTranslate)),
                                     _mm_mul_ps(mEntry0, XMVectorSplatX(aTranslate))),
                          _mm_mul_ps(mEntry2, XMVectorSplatZ(aTranslate)));
    kRows.r3 = _mm_or_ps(_mm_and_ps(kRows.r3, g_XMMask3), _mm_and_ps(aTranslate, g_XMMaskW));
    kRows.r3 = _mm_add_ps(_mm_mul_ps(kRows.r3, XMVectorSplatW(mTranslate)), _mm_and_ps(mTranslate, g_XMMask3));
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, kRows.r0);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, kRows.r1);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, kRows.r2);
    // Q14: retain the original unit scale initialization before the packed store replaces it.
    result.m_fScale = 1.0f;
    _mm_store_ps(&result.m_Translate.x, kRows.r3);
    return result;
}

// The product of the node transform and the bone transform.
// Q14: the PDB has one NiTransform::operator* for both products. Multiply is our name for a second spelling of the same
// math, because no shared body we tried matched both call sites.
// Q14: reuse three splats in X, Y, Z order for the node product and load the third row as an aligned vector.
__forceinline NiTransform Multiply(const NiTransform& left, const NiTransform& xform) {
    struct {
        XMVECTOR x, y, z;
    } splat;
    struct {
        __m128 r0, r1, r2, r3;
    } kRows;
    const __m128 aEntry0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    const __m128 mEntry2 = _mm_load_ps(left.m_Rotate.m_pEntry[2].m_pt);
    NiTransform result;
    const __m128 mTranslate = _mm_load_ps(&left.m_Translate.x);
    const __m128 mEntry0 = _mm_load_ps(left.m_Rotate.m_pEntry[0].m_pt);
    const __m128 mEntry1 = _mm_load_ps(left.m_Rotate.m_pEntry[1].m_pt);
    const __m128 aEntry1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    splat.x = XMVectorSplatX(aEntry0);
    splat.y = XMVectorSplatY(aEntry0);
    splat.z = XMVectorSplatZ(aEntry0);
    kRows.r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, splat.y), _mm_mul_ps(mEntry0, splat.x)),
                          _mm_mul_ps(_mm_load_ps(mEntry2.m128_f32), splat.z));
    const __m128 aEntry2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
    splat.x = XMVectorSplatX(aEntry1);
    splat.y = XMVectorSplatY(aEntry1);
    splat.z = XMVectorSplatZ(aEntry1);
    kRows.r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, splat.y), _mm_mul_ps(mEntry0, splat.x)),
                          _mm_mul_ps(_mm_load_ps(mEntry2.m128_f32), splat.z));
    const __m128 aTranslate = _mm_load_ps(&xform.m_Translate.x);
    splat.x = XMVectorSplatX(aEntry2);
    splat.y = XMVectorSplatY(aEntry2);
    splat.z = XMVectorSplatZ(aEntry2);
    kRows.r2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, splat.y), _mm_mul_ps(mEntry0, splat.x)),
                          _mm_mul_ps(_mm_load_ps(mEntry2.m128_f32), splat.z));
    kRows.r3 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(mEntry1, XMVectorSplatY(aTranslate)),
                                     _mm_mul_ps(mEntry0, XMVectorSplatX(aTranslate))),
                          _mm_mul_ps(mEntry2, XMVectorSplatZ(aTranslate)));
    kRows.r3 = _mm_or_ps(_mm_and_ps(kRows.r3, g_XMMask3), _mm_and_ps(aTranslate, g_XMMaskW));
    kRows.r3 = _mm_add_ps(_mm_mul_ps(kRows.r3, XMVectorSplatW(mTranslate)), _mm_and_ps(mTranslate, g_XMMask3));
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, kRows.r0);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, kRows.r1);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, kRows.r2);
    // Q14: retain the original unit scale initialization before the packed store replaces it.
    result.m_fScale = 1.0f;
    _mm_store_ps(&result.m_Translate.x, kRows.r3);
    return result;
}

__forceinline NiTransform Invert(const NiTransform& transform) {
    NiTransform dest;
    // Q14: the inverse also initializes unit scale before storing the packed result.
    dest.m_fScale = 1.0f;
    __m128 r0 = RotationRow(transform, 0);
    __m128 r1 = RotationRow(transform, 1);
    __m128 r2 = RotationRow(transform, 2);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = _mm_load_ps(&transform.m_Translate.x);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), r0), _mm_mul_ps(XMVectorSplatY(kNeg), r1)),
                           _mm_mul_ps(XMVectorSplatZ(kNeg), r2));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&dest.m_Translate.x, kT);
    return dest;
}

// A point through a scaled transform, one component at a time.
struct __declspec(align(16)) AlignedPoint : NiPoint3 {
    AlignedPoint() {}
    AlignedPoint(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    AlignedPoint(const __m128& vector) { _mm_store_ps(&x, vector); }
    AlignedPoint(const AlignedPoint& other) { _mm_store_ps(&x, _mm_load_ps(&other.x)); }
    AlignedPoint& operator=(const AlignedPoint& other) {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
        return *this;
    }
    AlignedPoint& operator=(const __m128& vector) {
        _mm_store_ps(&x, vector);
        return *this;
    }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
};
// Q14: add the aligned translation and scaled rotation by const reference.
inline AlignedPoint Add(const AlignedPoint& a, const AlignedPoint& b) {
    return AlignedPoint(_mm_add_ps(a, b));
}
__forceinline AlignedPoint TransformPoint(const NiTransform& transform, const NiPoint3& point) {
    AlignedPoint translate(transform.m_Translate);
    AlignedPoint rotated;
    rotated.x = transform.m_Rotate.m_pEntry[0].v.x * point.x + transform.m_Rotate.m_pEntry[1].v.x * point.y +
                transform.m_Rotate.m_pEntry[2].v.x * point.z;
    rotated.y = transform.m_Rotate.m_pEntry[0].v.y * point.x + transform.m_Rotate.m_pEntry[1].v.y * point.y +
                transform.m_Rotate.m_pEntry[2].v.y * point.z;
    rotated.z = transform.m_Rotate.m_pEntry[0].v.z * point.x + transform.m_Rotate.m_pEntry[1].v.z * point.y +
                transform.m_Rotate.m_pEntry[2].v.z * point.z;
    // Q14: load the rotated point from memory for the scale.
    return Add(translate, AlignedPoint(_mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set_ps1(transform.m_fScale))));
}

// A world axis turned by the matrix.
// Q14: stage three splats of the aligned axis, load all three rows explicitly and sum in one expression.
__forceinline AlignedPoint RotateAxis(CXMMATRIX matrix, const NiPoint3& axis) {
    const AlignedPoint vector(axis);
    const XMVECTOR x = XMVectorSplatX(vector);
    const XMVECTOR y = XMVectorSplatY(vector);
    const XMVECTOR z = XMVectorSplatZ(vector);
    return AlignedPoint(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, _mm_load_ps(matrix.r[0].m128_f32)),
                                              _mm_mul_ps(y, _mm_load_ps(matrix.r[1].m128_f32))),
                                   _mm_mul_ps(z, _mm_load_ps(matrix.r[2].m128_f32))));
}

__forceinline XMVECTOR TransformVector(const NiTransform& transform, FXMVECTOR point) {
    const XMVECTOR translate = _mm_load_ps(&transform.m_Translate.x);
    return XMVectorAdd(XMVectorMultiply(Rotate(transform.m_Rotate, point), XMVectorSplatW(translate)), translate);
}

// These shadow-state setters update the cached value and its dirty group together.
#define SET_CACHED_STATE(field, value, mask) do { RendererShadowState* state = ShadowState(); if (state->field != (value)) { state->field = (value); state->stateFlags |= (mask); } } while (false)

__forceinline void SetStencil(unsigned mode, unsigned reference) {
    RendererShadowState* state = ShadowState();
    if (state->stencilMode != mode || state->stencilRef != reference) {
        state->stateFlags |= 4;
        state->stencilMode = mode;
        state->stencilRef = reference;
    }
}

__forceinline void SetPixelSampler(unsigned slot, unsigned address, unsigned filter) {
    RendererShadowState* state = ShadowState();
    if (state->psAddress[slot] != address) {
        state->psSamplerBits |= 1u << slot;
        state->psAddress[slot] = address;
    }
    if (state->psFilter[slot] != filter) {
        state->psSamplerBits |= 1u << slot;
        state->psFilter[slot] = filter;
    }
}

// Q14: take the texture smart pointer by const reference.
__forceinline void SetPixelTexture(unsigned slot, const NiPointer<NiTexture>& source) {
    Texture* texture = source.m_pObject ? source.m_pObject->rendererTexture : nullptr;
    void* view = texture ? texture->view : 0;
    RendererShadowState* state = ShadowState();
    if (state->psTexture[slot] != view) {
        state->psResourceBits |= 1u << slot;
        state->psTexture[slot] = view;
        if (texture && state->psMinLOD[slot] != texture->minLOD) {
            state->psMinLOD[slot] = texture->minLOD;
            state->psSamplerBits |= 1u << slot;
        }
    }
}

inline float BoneTintScale() { return BSShaderManager_St_fBoneTintingTiming / fCharGenBoneTintScanTime_uValue_str; }

inline float TessellationFade(float distance) { return (distance - fTessFactorMinDistanceScale_uValue_str) / (fTessFactorMaxDistanceScale_uValue_str - fTessFactorMinDistanceScale_uValue_str); }

inline float AlphaRef(uint8_t ref) { return ref * 0.003921568859368563f + 0.003921529278159141f; }
// The square root from the reciprocal estimate and one Newton step.
inline float FastSqrt(float square) {
    union {
        float value;
        int bits;
    } estimate;
    estimate.value = square;
    estimate.bits = 0x5f3759df - (estimate.bits >> 1);
    return square * ((1.5f - 0.5f * square * estimate.value * estimate.value) * estimate.value);
}

inline float Lerp(float from, float to, float t) { return (to - from) * t + from; }
inline float WindTime() { return BSShaderManager_St_fTimerValues_5 * 0.0016666667f * 6.28318f; }
inline void SetWindParams(float* out) {
    out[0] = BSShaderManager_fWindMinSpeed * 300.0f;
    out[1] = BSShaderManager_fWindMaxSpeed * 300.0f;
    out[2] = BSShaderManager_fWindFrequency;
}

// The bone tinting list selects up to 128 bones, one bit each in four replicated shader registers.
struct BoneMasks {
    struct Mask {
        unsigned x, y, z, w;
        void Set(unsigned value) { x = y = z = w = value; }
    } masks[4];
};
struct IntegerListExtra {
    void* vtable;
    unsigned refCount;
    const char* name;
    unsigned count;
    int* values;
};
// One dismemberment hit: two transforms, the local plane basis and the attachment node.
struct DismemberRecord {
    NiTransform transform, reference;
    NiPoint3 position, pivotOffset, normal, f3RefPoseBinormal, f3RefPoseTangent;
    NiAVObject* node;
    float displacement, size, tessellation;
    bool flipped;
};
namespace BSDismember {
struct BSShaderDismembermentExtraData {
    void* vtable;
    unsigned refCount;
    const char* name;
    struct HitStorage {
        DismemberRecord* records;
        unsigned capacity;
    } storage;
    unsigned count;
};
} // namespace BSDismember
static_assert(offsetof(DismemberRecord, node) == 0xc0 && offsetof(DismemberRecord, flipped) == 0xd4,
              "dismemberment geometry");

// The geometry constant group of an optional hull or domain shader.
template <class Shader> inline ConstantGroup* GeometryGroup(Shader* shader) {
    ConstantGroup* group = nullptr;
    if (shader)
        group = BSGraphics_gRenderer.GetShaderConstantGroup(shader, kGeometryConstants);
    return group;
}

inline bool IsExactKindOf(const NiRTTI& rtti, const BSShaderProperty* property) {
    if (property)
        return property->GetRTTI() == &rtti;
    return false;
}

// The shader manager's shared state.
struct ShaderManager {
    static float CharacterSpecular() { return fLODLandSpecScale_uValue_str; }
    static float CharacterSmoothness() { return fLODLandSpecPower_uValue_str; }
    static BSFadeNode* DefaultFadeNode() { return BSFadeNode_spNullFadeNode; }
    static const NiAVObject* Camera() { return BSShaderManager_spCamera; }
    static float Timer() { return BSShaderManager_St_fTimerValues_5; }
    static float LandscapeBlendStart() { return BSShaderManager_St_kfGriddArrayLerpStart; }
    static float FadeTime() { return BSShaderManager_St_fLandLOFadeSeconds; }
    static const Point2& LandscapeCenterStart() { return BSShaderManager_St_kOldGridArrayCenter_x; }
    static const Point2& LandscapeCenterEnd() { return BSShaderManager_St_kGridArrayCenter_x; }
};

// src: PC_PDB_2019 0x142863c20
void BSDFPrePassShader::SetupGeometry(BSRenderPass* apCurrentPass) {
    BSLightingShaderProperty* property = static_cast<BSLightingShaderProperty*>(apCurrentPass->pShaderProperty);
    if (property->GetFlag(BSShaderProperty::TwoSided)) {
        RendererShadowState* state = ShadowState();
        if (state->cullMode != 0) {
            state->stateFlags |= 8;
            state->cullMode = 0;
        }
    }
    const float environmentStrength = BSShaderManager_St->fWorldWetnessLevel;
    ConstantGroup* vertex = MapGeometryGroup(BSShader_pCurrentVertexShader);
    ConstantGroup* pixel = MapGeometryGroup(BSShader_pCurrentPixelShader);
    ConstantGroup* hull = GeometryGroup(BSShader_pCurrentHullShader);
    ConstantGroup* domain = GeometryGroup(BSShader_pCurrentDomainShader);
    BSGeometry* geometry = apCurrentPass->pGeometry;
    if (geometry->type == 15) {
        BSCombinedTriShape* shape = static_cast<BSCombinedTriShape*>(geometry);
        Texture* previous = nullptr;
        float index = 0.0f;
        for (unsigned i = 0; i < shape->uiNumObjects; ++i) {
            Texture* texture = static_cast<Texture**>(shape->EnvMapArray.storage.data)[i];
            if (!texture && environmentStrength > 0.0f)
                texture = BSShaderManager_St->spWetnessEnvMap.m_pObject->rendererTexture;
            if (previous != texture) {
                previous = texture;
                GetEnvironmentIndex(texture, index);
            }
            shape->pCombinedData[i].CubeMapIndex = index;
        }
        return;
    }
    const unsigned int features = uiCurrentTechniqueID;
    BSMergeInstancedTriShape* merge = geometry->IsMergeInstancedTriShape();
    bool hasMerge = merge != 0;
    if (hasMerge) {
        GeometryStreams* streams = merge->rendererData;
        BSGraphics_Renderer_VSSetBufferSR_VertexBuffer(&BSGraphics_gRenderer, 4, streams->vertexBuffer);
        BSGraphics_Renderer_VSSetBufferSR_IndexBuffer(&BSGraphics_gRenderer, 6, streams->indexBuffer);
        BSGraphics_gRenderer.VSSetBufferSR(7, merge->pLookupTableBuffer);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(8, merge->pShapeDataBuffer);
        if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[22])) {
            const unsigned* constants = merge->pVertexShaderConstants;
            CopyRegisterConstants(reinterpret_cast<unsigned*>(slot.Data()), constants, 0, 8);
        }
        if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[23])) {
            unsigned* out = reinterpret_cast<unsigned*>(slot.Data());
            CopyRegisterConstants(out, merge->pVertexShaderConstants, 4, 8);
            out[2] = merge->GetStartIndex(apCurrentPass->ucLODMode);
        }
    }
    float* environment = PS(pixel, 20);
    if (property->GetFlag(BSShaderProperty::EnvironmentMap) || environmentStrength > 0.0f) {
        BSLightingShaderMaterialEnvmap* envmap = property->GetFlag(BSShaderProperty::EnvironmentMap)
            ? static_cast<BSLightingShaderMaterialEnvmap*>(property->material) : nullptr;
        BSLightingShaderMaterialBase* material = property->material;
        // Q14: keep the source separate and give the wetness fallback an explicit null arm.
        Texture* source = TextureData(envmap ? envmap->envMap : nullptr);
        Texture* texture = source;
        if (!source)
            texture = environmentStrength > 0.0f ? TextureData(BSShaderManager_St->spWetnessEnvMap.m_pObject) : nullptr;
        // Q14: write zero separately for a missing texture and an out-of-range slot.
        if (texture) {
            const unsigned slot = BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture(texture);
            if (slot < 255)
                environment[0] = static_cast<float>(slot) + 1.0f;
            else
                environment[0] = 0.0f;
        } else {
            environment[0] = 0.0f;
        }
        environment[1] = static_cast<float>(property->GetFlag(BSShaderProperty::EnvironmentMap));
        environment[2] = property->GetFlag(BSShaderProperty::EnvironmentMap) ? envmap->envMapScale : 0.0f;
        environment[3] = material->wetEnvMapScale;
    } else {
        environment[0] = 0.0f;
        environment[1] = 0.0f;
        environment[2] = 0.0f;
        environment[3] = 0.0f;
    }
    BSEffectShaderData* effect = property->effectData;
    if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[24])) {
        float* out = slot.Data();
        RendererShadowState* state = ShadowState();
        for (unsigned i = 0; i < 4; ++i) {
            out[4 * i] = BSShaderManager_actorVegetationCollisionsS[i].x - state->posAdjust.m128_f32[0];
            out[4 * i + 1] = BSShaderManager_actorVegetationCollisionsS[i].y - state->posAdjust.m128_f32[1];
            out[4 * i + 2] = BSShaderManager_actorVegetationCollisionsS[i].z;
            out[4 * i + 3] = BSShaderManager_actorVegetationCollisionsS[i].w;
        }
    }
    XMMATRIX kobjmat;
    if (!(features & 4)) {
        kobjmat = GetXMFromNi(geometry->world);
        const XMMATRIX previousWorld = GetXMFromNi(geometry->previousWorld);
        float *current, *previous;
        if (domain) {
            current = domain->data + BSShader_pCurrentDomainShader->offsets[1];
            previous = domain->data + BSShader_pCurrentDomainShader->offsets[2];
        } else {
            current = VS(vertex, 1);
            previous = VS(vertex, 2);
        }
        *reinterpret_cast<XMMATRIX*>(current) = XMMatrixTranspose(kobjmat);
        *reinterpret_cast<XMMATRIX*>(previous) = XMMatrixTranspose(previousWorld);
    } else {
        if (uiCurrentTechniqueID & (1u << 30)) {
            // Q14: spell out the local static initialization because the guard and destructor lack bindings.
            if (!(S19_BSDFPrePassShader & 1)) {
                S19_BSDFPrePassShader |= 1;
                new (&strBoneTintingED_BSDFPrePassShader) BSFixedString("BTED");
                atexit(atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED);
            }
            IntegerListExtra* list = static_cast<IntegerListExtra*>(NiObjectNET_GetExtraData(geometry, strBoneTintingED_BSDFPrePassShader));
            if (list) {
                const unsigned count = list->count;
                const int* values = list->values;
                BoneMasks* out = reinterpret_cast<BoneMasks*>(VS(vertex, 21));
                unsigned uimask[4] = {0, 0, 0, 0};
                for (unsigned i = 0; i < count; ++i) {
                    const int bone = values[i];
                    uimask[(bone >> 5) & 3] |= 1u << (bone & 31);
                }
                out->masks[0].Set(uimask[0]);
                out->masks[1].Set(uimask[1]);
                out->masks[2].Set(uimask[2]);
                out->masks[3].Set(uimask[3]);
                *PS(pixel, 19) = BoneTintScale();
                SetPixelTexture(13, spBoneTintingMaskTexture);
                SetPixelSampler(13, 0, 3);
                SetPixelTexture(14, spBoneTintingScanTexture);
                SetPixelSampler(14, 0, 3);
            } else {
                BoneMasks* out = reinterpret_cast<BoneMasks*>(VS(vertex, 21));
                memset(&out->masks[0], 0, sizeof(out->masks[0]));
                memset(&out->masks[1], 0, sizeof(out->masks[1]));
                memset(&out->masks[2], 0, sizeof(out->masks[2]));
                memset(&out->masks[3], 0, sizeof(out->masks[3]));
            }
        }
        BSDismember::BSShaderDismembermentExtraData* extra =
            static_cast<BSDismember::BSShaderDismembermentExtraData*>(NiObjectNET_GetExtraData(geometry, BSDismember_BSShaderDismembermentExtraData_sTag));
        if (extra && extra->count > 0) {
            const RendererShadowState* state = ShadowState();
            NiTransform boneMatrix;
            boneMatrix = geometry->skinInstance->transform;
            const DismemberRecord& hit = extra->storage.records[0];
            boneMatrix = hit.transform * boneMatrix;
            const NiTransform& nodeWorld = hit.node->world;
            // Q14: bind the product, aligned input and inverse temporaries by const reference.
            const NiTransform& hitWorld = Multiply(nodeWorld, boneMatrix);
            const NiPoint3 hitPosOrig = hit.position;
            const AlignedPoint& localPosition = AlignedPoint(hitPosOrig);
            const NiPoint3 localNormal = hit.normal;
            const NiPoint3 refPoseBinormal = hit.f3RefPoseBinormal;
            const NiPoint3 refPoseTangent = hit.f3RefPoseTangent;
            const NiTransform& inverse = Invert(hit.reference);
            const NiPoint3 pivotoffset = hit.pivotOffset;
            const AlignedPoint invOriginOffset(TransformPoint(inverse, pivotoffset));
            // Q14: hold the three node rows in one matrix across the axis rotations.
            XMMATRIX nodeRotation;
            nodeRotation.r[0] = RotationRow(hit.node->world, 0);
            nodeRotation.r[1] = RotationRow(hit.node->world, 1);
            nodeRotation.r[2] = RotationRow(hit.node->world, 2);
            AlignedPoint hitNormal, hitBinormal, hitTangent;
            // Q14: declare the output before hitPosAdj and transform the separate input after the axes.
            AlignedPoint hitPos;
            AlignedPoint hitPosAdj(TransformVector(hitWorld, invOriginOffset));
            _mm_store_ps(&hitNormal.x, RotateAxis(nodeRotation, hit.flipped ? -NiPoint3_UNIT_X : NiPoint3_UNIT_X));
            _mm_store_ps(&hitTangent.x, RotateAxis(nodeRotation, NiPoint3_UNIT_Y));
            _mm_store_ps(&hitBinormal.x, RotateAxis(nodeRotation, NiPoint3::UNIT_Z));
            hitPos = TransformVector(hitWorld, localPosition);
            const float distance = XMVectorGetX(XMVector3Dot(_mm_sub_ps(hitPosAdj, hitPos), hitNormal));
            hitPosAdj = _mm_sub_ps(hitPosAdj, _mm_mul_ps(_mm_set_ps1(distance), hitNormal));
            if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[9]))
                Write3(slot.Data(), hitPosOrig);
            if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[10])) {
                float* out = slot.Data();
                Write3(out, -localNormal);
                out[3] = extra->storage.records[0].flipped ? -1.0f : 1.0f;
            }
            if (hull) {
                if (ConstantSlot slot = ConstantSlot(hull, BSShader_pCurrentHullShader->offsets[9])) {
                    float tessellation = extra->storage.records[0].tessellation;
                    if (property->fadeNode != ShaderManager::DefaultFadeNode() && property->fadeNode && ShaderManager::Camera()) {
                        const NiPoint3 offset = geometry->world.m_Translate - ShaderManager::Camera()->world.m_Translate;
                        const float distance = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
                        float level = TessellationFade(distance) * (1.0f - tessellation) + tessellation;
                        if (tessellation < level)
                            level = tessellation;
                        tessellation = level < 1.01f ? 1.01f : level;
                    }
                    float* out = slot.Data();
                    out[0] = hitPos.x - state->posAdjust.m128_f32[0];
                    out[1] = hitPos.y - state->posAdjust.m128_f32[1];
                    out[2] = hitPos.z - state->posAdjust.m128_f32[2];
                    out[3] = tessellation;
                }
                if (ConstantSlot slot = ConstantSlot(hull, BSShader_pCurrentHullShader->offsets[14])) {
                    float* out = slot.Data();
                    out[0] = hitPosAdj.x - state->posAdjust.m128_f32[0];
                    out[1] = hitPosAdj.y - state->posAdjust.m128_f32[1];
                    out[2] = hitPosAdj.z - state->posAdjust.m128_f32[2];
                }
                if (ConstantSlot slot = ConstantSlot(hull, BSShader_pCurrentHullShader->offsets[11])) {
                    float* out = slot.Data();
                    out[0] = -hitNormal.x;
                    out[1] = -hitNormal.y;
                    out[2] = -hitNormal.z;
                    out[3] = extra->storage.records[0].size;
                }
            }
            if (domain) {
                if (ConstantSlot slot = ConstantSlot(domain, BSShader_pCurrentDomainShader->offsets[9])) {
                    float* out = slot.Data();
                    out[0] = hitPos.x - state->posAdjust.m128_f32[0];
                    out[1] = hitPos.y - state->posAdjust.m128_f32[1];
                    out[2] = hitPos.z - state->posAdjust.m128_f32[2];
                    out[3] = extra->storage.records[0].displacement;
                }
                if (ConstantSlot slot = ConstantSlot(domain, BSShader_pCurrentDomainShader->offsets[11])) {
                    float* out = slot.Data();
                    out[0] = -hitNormal.x;
                    out[1] = -hitNormal.y;
                    out[2] = -hitNormal.z;
                    out[3] = extra->storage.records[0].size;
                }
                if (ConstantSlot slot = ConstantSlot(domain, BSShader_pCurrentDomainShader->offsets[12]))
                    Write3(slot.Data(), hitBinormal);
                if (ConstantSlot slot = ConstantSlot(domain, BSShader_pCurrentDomainShader->offsets[13]))
                    Write3(slot.Data(), hitTangent);
                if (ConstantSlot slot = ConstantSlot(domain, BSShader_pCurrentDomainShader->offsets[14])) {
                    float* out = slot.Data();
                    out[0] = hitPosAdj.x - state->posAdjust.m128_f32[0];
                    out[1] = hitPosAdj.y - state->posAdjust.m128_f32[1];
                    out[2] = hitPosAdj.z - state->posAdjust.m128_f32[2];
                }
            }
            if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[13])) {
                XMMATRIX* out = reinterpret_cast<XMMATRIX*>(slot.Data());
                const XMMATRIX kmat(_mm_and_ps(hitTangent, g_XMMask3), _mm_and_ps(hitBinormal, g_XMMask3),
                                    _mm_and_ps(hitNormal, g_XMMask3), g_XMIdentityR3);
                *out = DirectX_XMMatrixMultiplyTranspose(kmat, ShadowState()->view);
            }
            if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[14])) {
                float* tangentOut = slot.Data();
                float* binormalOut = PS(pixel, 15);
                if (features & (1u << 13)) {
                    Write3(tangentOut, refPoseBinormal);
                    Write3(binormalOut, refPoseTangent);
                } else {
                    Write3(tangentOut, hitBinormal);
                    Write3(binormalOut, hitTangent);
                }
            }
        }
    }

    if (features & (1u << 18)) {
        float* out = PS(pixel, 4);
        BSLightingShaderMaterialBase* base = property->material;
        if (base->GetFeature() == 5) {
            BSLightingShaderMaterialSkinTint* material = static_cast<BSLightingShaderMaterialSkinTint*>(base);
            const NiColorA tint = {powf(material->tint.x, 2.2f), powf(material->tint.y, 2.2f),
                                       powf(material->tint.z, 2.2f), material->tint.w};
            *reinterpret_cast<NiColorA*>(out) = tint;
        } else {
            *reinterpret_cast<NiColorA*>(out) = NiColorA_BLACK;
        }
    } else if (features & (1u << 26)) {
        *PS(pixel, 4) = property->material->lookupScale;
    }
    const unsigned int projected = features & (1u << 23);
    if (projected && !(features & (1u << 10))) {
        XMMATRIX* out = reinterpret_cast<XMMATRIX*>(VS(vertex, 3));
        const XMVECTOR translate = _mm_load_ps(&geometry->world.m_Translate.x);
        kobjmat = ObjectMatrix(geometry->world, translate, ShadowState()->posAdjust);
        *out = DirectX_XMMatrixMultiplyTranspose(kobjmat, ShadowState()->view);
        BSShaderManager_xmPipBoyWorldView = XMMatrixTranspose(*out);
    }
    if (features & (1u << 10)) {
        BSFadeNode* node = property->fadeNode;
        if (node == ShaderManager::DefaultFadeNode())
            node = nullptr;
        BSLeafAnimNode* tree = node ? node->IsLeafAnimNode() : nullptr;
        float* out = VS(vertex, 16);
        out[0] = BSShaderManager_fWindAngle;
        out[1] = 0.0f;
        out[2] = tree ? tree->previousWindTime : 0.0f;
        out[3] = WindTime();
        if (tree)
            tree->previousWindTime = out[3];
        if (BSShader_pCurrentVertexShader->offsets[7] != 255) {
            const float distance = tree ? FastSqrt(tree->distanceSquared) : 0.0f;
            const float begin = BSShaderManager_St_fLeafAnimDampenDistStartSPU, end = BSShaderManager_St_fLeafAnimDampenDistEndSPU;
            float amplitude = tree ? tree->GetAdjustedAmplitude() : 1.0f;
            float strength = Lerp(amplitude, 0.0f, (distance - begin) / (end - begin));
            if (strength < 0.0f)
                strength = 0.0f;
            if (amplitude >= strength)
                amplitude = strength;
            const float radius = node && node->worldBound.radius > 0.0f ? node->worldBound.radius * 2.0f : FLT_MAX;
            float* params = VS(vertex, 7);
            params[0] = radius;
            params[1] = 0.0f;
            params[2] = tree ? amplitude : 0.0f;
            params[3] = tree ? tree->animationFactor : 1.0f;
        }
        if (projected && IsExactKindOf(BSGrassShaderProperty_ms_RTTI, apCurrentPass->pShaderProperty))
            out[1] = static_cast<BSGrassShaderProperty*>(apCurrentPass->pShaderProperty)->windScale;
        SetWindParams(VS(vertex, 17));
    }
    if (features & 0x80) {
        BSGrassShaderProperty* grass = static_cast<BSGrassShaderProperty*>(apCurrentPass->pShaderProperty);
        const float time = WindTime() * grass->windScale, previousTime = grass->windTime;
        grass->windTime = time;
        if (features & 1) {
            float* out = VS(vertex, 16);
            out[0] = BSShaderManager_fWindAngle;
            out[1] = 0.0f;
            out[2] = previousTime;
            out[3] = time;
            SetWindParams(VS(vertex, 17));
            if (ConstantSlot slot = ConstantSlot(vertex, BSShader_pCurrentVertexShader->offsets[18])) {
                Write4(slot.Data(), BSGrassShaderProperty_fGrassFadeParameters);
            }
        }
        float* scale = VS(vertex, 15);
        // Q14: write all four grass scale components in each arm.
        if (grass->GetFlag(BSShaderProperty::UniformScale)) {
            scale[0] = 1.0f;
            scale[1] = 1.0f;
            scale[2] = 1.0f;
            scale[3] = 1.0f;
        } else {
            scale[0] = 0.0f;
            scale[1] = 0.0f;
            scale[2] = 1.0f;
            scale[3] = 1.0f;
        }
    }
    NiAlphaProperty* alpha = apCurrentPass->GetAlphaProperty();
    const bool alphaTested = (features >> 8) & 1;
    const bool layeredMaterial = (features >> 5) & 1;
    bool useEffect;
    if (!layeredMaterial && (features & (1u << 24))) {
        useEffect = true;
    } else {
        SetupGeometryAlphaBlending(alpha, property);
        useEffect = false;
    }
    if ((alpha && (alpha->flags & 1)) || alphaTested || useEffect) {
        float* out = PS(pixel, 2);
        if (useEffect) {
            if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[17])) {
                float* params = slot.Data();
                params[1] = params[3] = 0.0f;
                if (effect) {
                    params[0] = AlphaRef(effect->alphaTestRef);
                    params[3] = 1.0f;
                    BSGraphics_gRenderer.SetTexture(12, TextureData(effect->blockOutTexture));
                    BSGraphics_gRenderer.SetTextureMode(12, kPrePassTextureAddress, kLinearFilter);
                }
                params[2] = apCurrentPass->ucLODMode & 0x80 ? property->fadeNode->meshLODFade : property->alpha;
                params[1] = property->GetFlag(BSShaderProperty::InvertedFadePattern) ? -1.0f : 1.0f;
                BSGraphics_gRenderer.SetTexture(15, TextureData(BSGraphics_gState_pDefaultTextureDissolvePattern_m_pObject));
                BSGraphics_gRenderer.SetTextureMode(15, kPrePassTextureAddress, kPointFilter);
            }
        }
        if (alphaTested || (alpha && (alpha->flags & 1))) {
            float threshold = AlphaRef(alpha->alphaTestRef);
            if (alpha->alphaTestRef == 4)
                threshold += 0.003921568859368563f;
            out[3] = threshold;
        }
    }
    if (features & (1u << 15)) {
        float* out = PS(pixel, 3);
        out[0] = property->alpha;
        out[1] = alpha && (alpha->flags & 1) ? 1.0f : 0.0f;
        if (alpha && (alpha->flags & 1) && (features & (1u << 17))) {
            RendererShadowState* state = ShadowState();
            if (state->writeMode != 2) {
                state->stateFlags |= 16;
                state->writeMode = 2;
            }
        }
    }
    float* emittance = PS(pixel, 2);
    emittance[0] = powf(property->Emittance().red * property->emitColorScale, 2.2f);
    emittance[1] = powf(property->Emittance().green * property->emitColorScale, 2.2f);
    emittance[2] = powf(property->Emittance().blue * property->emitColorScale, 2.2f);
    if (features & (1u << 14)) {
        const BSLightingShaderMaterialGlowmap* glowmap =
            static_cast<const BSLightingShaderMaterialGlowmap*>(property->material);
        BSGraphics_gRenderer.SetTexture(3, TextureData(glowmap->glowTexture));
        SetPixelSampler(3, 3, 1);
    }
    const unsigned int layered = features & 32;
    if (layered) {
        float* out = VS(vertex, 20);
        float blend = (ShaderManager::Timer() - ShaderManager::LandscapeBlendStart()) / (ShaderManager::FadeTime() * 6.0f);
        if (blend < 0.0f)
            blend = 0.0f;
        else if (blend > 1.0f)
            blend = 1.0f;
        const Point2 lerpedcenter = ShaderManager::LandscapeCenterStart() + (ShaderManager::LandscapeCenterEnd() - ShaderManager::LandscapeCenterStart()) * blend;
        if (blend == 1.0f)
            BSShaderManager_St_bLODFadeInProgress = false;
        BSLightingShaderMaterialLandscape* material =
            static_cast<BSLightingShaderMaterialLandscape*>(geometry->shaderProperty->material);
        out[0] = material->tileParams.x;
        out[1] = material->tileParams.y;
        out[2] = lerpedcenter.x;
        out[3] = lerpedcenter.y;
        BSGraphics_gRenderer.SetTexture(14, TextureData(material->layerTexture));
        RendererShadowState* state = ShadowState();
        if (state->psAddress[14] != 0) {
            state->psSamplerBits |= 1u << 14;
            state->psAddress[14] = 0;
        }
    }
    if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[1])) {
        float* out = slot.Data();
        const BSLightingShaderMaterialBase* material = property->material;
        out[2] = material->backLightPower;
        out[3] = material->subsurfaceRolloff;
        if (features & (1u << 9)) {
            out[0] = ShaderManager::CharacterSmoothness();
            out[1] = ShaderManager::CharacterSpecular();
        } else {
            out[0] = material->smoothness;
            out[1] = property->GetFlag(BSShaderProperty::Specular) ? material->specularColorScale : 0.0f;
        }
    }
    if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[7])) {
        const BSLightingShaderMaterialBase* material = property->material;
        float* out = slot.Data();
        if ((hasMerge || !(features & (1u << 28))) && !layered) {
            out[0] = material->wetPowerScale;
            out[1] = material->wetSpecScale;
        } else {
            out[0] = -1.0f;
            out[1] = -1.0f;
        }
    }
    const BSLightingShaderMaterialBase* material = property->material;
    if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[8])) {
        float* out = slot.Data();
        out[0] = material->wetSpecScale;
        out[1] = material->wetPowerScale;
        out[2] = material->wetSpecMin;
        out[3] = material->wetMetalness;
        if (layered) {
            const BSLightingShaderMaterialLandscape* landscape =
                static_cast<const BSLightingShaderMaterialLandscape*>(property->material);
            for (unsigned i = 0; i < landscape->layerCount; ++i) {
                if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[10 + i])) {
                    float* params = slot.Data();
                    params[0] = landscape->specScale[i];
                    params[1] = landscape->specPower[i];
                    params[2] = landscape->specMin[i];
                    params[3] = landscape->metalness[i];
                }
            }
        } else {
            BSLightingShaderMaterialBase* base = property->material;
            if (base->GetFeature() == 1) {
                const BSLightingShaderMaterialEnvmap* envmap = static_cast<const BSLightingShaderMaterialEnvmap*>(base);
                if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[8])) {
                    float* params = slot.Data();
                    params[0] = static_cast<float>(envmap->maskControl);
                    params[1] = static_cast<float>(envmap->specControl);
                }
            }
        }
    }
    if (ConstantSlot slot = ConstantSlot(pixel, BSShader_pCurrentPixelShader->offsets[9])) {
        float* out = slot.Data();
        out[0] = material->wetEnvMapScale;
        out[1] = material->wetFresnelPower;
        out[2] = material->wetMetalness;
        out[3] = 0.0f;
    }

    if (property->GetFlag(BSShaderProperty::WeaponBlood)) {
        RendererShadowState* state = ShadowState();
        if (state->blendMode != 6) {
            state->stateFlags |= 16;
            state->blendMode = 6;
        }
    }
    if (apCurrentPass->eAccumulationHint == 10) {
        const float fFadeAmount = (apCurrentPass->ucLODMode & 0x80) > 0 ? property->fadeNode->meshLODFade : property->fadeNode->currentFade;
        SetStencil(11, static_cast<uint8_t>(static_cast<unsigned>(fFadeAmount * 31.0f)));
    } else {
        unsigned int stencilRef = property->stencilRef;
        if (stencilRef) {
        SetStencil(1, stencilRef);
    } else {
        if (geometry->skinInstance || geometry->type == 4 || apCurrentPass->bFirstPerson) {
            if (!(property->GetFlag(BSShaderProperty::MultiTextureLandscape)) &&
                !(property->GetFlag(BSShaderProperty::LandscapeBlend)))
                stencilRef = 1;
        }
        SetStencil(1, stencilRef);
    }
    }
    if (apCurrentPass->pDebrisInstanceGroupPass) {
        if (property->GetFlag(BSShaderProperty::DepthWrite))
            SET_CACHED_STATE(depthMode, 3, 4);
        else
            SET_CACHED_STATE(depthMode, 1, 4);
    }
    BSGraphics_gRenderer.FlushConstantGroup(vertex, pixel);
    BSGraphics_gRenderer.ApplyConstantGroupVSPS(vertex, pixel, kGeometryConstants);
    if (domain) {
        UnmapGroup(domain);
        CheckCurrentThread();
        BSGraphics_pContext->DSSetConstantBuffers(2, 1, &domain->buffer);
    }
    if (hull) {
        UnmapGroup(hull);
        CheckCurrentThread();
        BSGraphics_pContext->HSSetConstantBuffers(2, 1, &hull->buffer);
    }
}
