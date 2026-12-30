// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiMatrix3.h"
#include "NiObject.h"
#include <intrin.h>
#include <algorithm>
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "NiAVObject.h"
#include "MemoryManager.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiCollisionObject.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSMultiBoundRoom.h"
#include "types/NiSwitchNode.h"
#include "types/NiCamera.h"
#include "types/BSCompoundFrustum.h"
#include "shared/NiTNewInterface.h"

// @f4 0x14285acb0  bsshader/BSLight.cpp:146
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSLight_TestFrustumCull {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

struct NiBound {
    NiPoint3 center;
    float radius;
};
// Both point operands need 16-byte alignment for packed loads.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
};
static inline AlignedPoint TransformPoint(const NiTransform &world, const NiPoint3 &p) {
    AlignedPoint origin(world.m_Translate);
    AlignedPoint rotated;
    const NiPoint4 *rows = world.m_Rotate.m_pEntry;
    rotated.x = rows[0].v.x * p.x + rows[1].v.x * p.y + rows[2].v.x * p.z;
    rotated.y = rows[0].v.y * p.x + rows[1].v.y * p.y + rows[2].v.y * p.z;
    rotated.z = rows[0].v.z * p.x + rows[1].v.z * p.y + rows[2].v.z * p.z;
    origin += _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(world.m_fScale));
    return origin;
}
class BSFadeNode;
struct NiAVObject : NiRefObject {
    virtual const void *GetRTTI() const;
    virtual const NiAVObject *IsNode() const;
    virtual NiAVObject *IsNode();
    virtual NiAVObject *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    char namedObject[0x28 - 0x10];
    NiAVObject *parent;
    char localTransform[0x70 - 0x30];
    NiTransform world;
    NiBound bound;
    char previousWorld[0x108 - 0xc0];
    unsigned __int64 flags;
    bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BSFadeNode : public NiAVObject {
  public:
    struct FadeUpdateData;
    void OnVisibleFrameOnly();
    bool UpdateFadeAmount(float afMaxAlpha, const FadeUpdateData &arData);
    char fadeState[0x118 - 0x110];
    float maxAlpha;
    char geometryData[0x1a0 - 0x11c];
    float currentFade;
};
struct NiLight : NiAVObject {
    char lightData[0x12c - 0x110];
    NiPoint3 color;
    float radius;
};
struct NiCamera : NiAVObject {
    char projection[0x194 - 0x110];
    float lodAdjust;
};
struct NiPlane {
    NiPoint3 normal;
    float constant;
    float distance(const NiPoint3 &p) const {
        NiPoint3 n = normal;
        return n.Dot(p) - constant;
    }
};
class NiCullingProcess {
  public:
    char cullingState[0x18];
    NiCamera *camera;
    char frustum[0x3c - 0x20];
    NiPlane planes[6];
    unsigned activePlanes;
};
struct BSGeometry : NiAVObject {
    char objectState[0x120 - 0x110];
    NiBound localBound;
};
struct ShapeRef {
    BSGeometry *object;
    ShapeRef(BSGeometry *p) : object(p) {
        if (object)
            object->IncRefCount();
    }
    ~ShapeRef() {
        if (object)
            object->DecRefCount();
    }
    operator BSGeometry *() const { return object; }
};
class BSLight : public NiRefObject {
  public:
    unsigned TestFrustumCull(NiCullingProcess &arCuller);
    void CreateConeGeometry();
    float fLODDimmer;
    float fLuminance;
    unsigned usFrustumCull;
    char lightingData[0xb8 - 0x1c];
    NiLight *spLight;
    char projectionData[0x148 - 0xc0];
    BSGeometry *spGeometry;
    char shadowData[0x171 - 0x150];
    bool bAmbientLight;
    char cachedState[0x17c - 0x172];
    bool bOccluded;
    enum eShape { Cone = 6 };
    eShape kShape;
};
extern NiPoint3 NiColor_BLACK;
struct BSFadeNode::FadeUpdateData {
    NiPoint3 position;
    float distanceScale;
};

// src: PC_PDB_2019 0x14285acb0
unsigned BSLight::TestFrustumCull(NiCullingProcess &arCuller) {
    unsigned short culled = 0;
    bool missing;
    {
        ShapeRef shape(spGeometry);
        missing = !shape;
    }
    if (missing && kShape == Cone)
        CreateConeGeometry();
    NiBound bound;
    if (kShape == Cone) {
        bound = spGeometry->localBound;
        bound.center = TransformPoint(spLight->world, bound.center);
    } else {
        bound.center = spLight->world.m_Translate;
        bound.radius = spLight->radius;
    }
    spLight->bound = bound;
    NiLight *light = spLight;
    if ((spLight->flags & 1) || bOccluded || (spLight->color == NiColor_BLACK && !bAmbientLight))
        culled = 255;
    for (unsigned i = 0; i < 6 && culled != 255; ++i) {
        const NiPlane &p = arCuller.planes[i];
        if ((arCuller.activePlanes & (1u << i)) && p.distance(bound.center) <= -bound.radius)
            culled = 255;
    }
    float fade = fLODDimmer;
    if (culled != 255)
        fade = 1.0f;
    if (light && light->parent && light->parent->hasFlag(14)) {
        BSFadeNode *node = light->parent->IsFadeNode();
        if (node) {
            if (culled != 255)
                node->OnVisibleFrameOnly();
            BSFadeNode::FadeUpdateData udData = {arCuller.camera->world.m_Translate,
                                                 arCuller.camera->lodAdjust};
            node->UpdateFadeAmount(node->maxAlpha, udData);
            fade = node->currentFade;
        }
    }
    fLODDimmer = fade;
    usFrustumCull = culled;
    return usFrustumCull;
}
}   // namespace ns_BSLight_TestFrustumCull
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14285ba90  bsshader/BSLight.cpp:781
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSLight_BoundWithinLightRadius {
#define NIPOINT3OPS_SPECIAL_MEMBERS


extern NiRTTI NiDirectionalLight_ms_RTTI;

struct BSGraphicsState
{
    uint64_t uiRenderStateBlock[96];
    NiPoint3 kEyePos;
};

extern BSGraphicsState* BSShaderManager_St;







class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    NiBound ModelBound;
    void* m_pvRendererData;
};

// src: PC_PDB_2019 0x14285ba90
class BSLight : public NiRefObject
{
public:
    bool BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const;

private:
    float fLODDimmer;
    float fLuminance;
    unsigned int usFrustumCull;
    __m128 kGoboProjection[4];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiLight* spLight;
};

// src: PC_PDB_2019 0x14285ba90
bool BSLight::BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const
{
    if (!apLight)
    {
        apLight = spLight;
    }

    if (apLight->GetRTTI() == &NiDirectionalLight_ms_RTTI)
    {
        return true;
    }

    NiPoint3 kLightDelta = apLight->m_kWorld.m_Translate;
    kLightDelta -= apBound.m_kCenter;
    kLightDelta -= BSShaderManager_St->kEyePos;
    float fDist = sqrtf(kLightDelta.x * kLightDelta.x + kLightDelta.y * kLightDelta.y + kLightDelta.z * kLightDelta.z);
    return (fDist - apBound.m_fRadius * afRadiusScale) < apLight->m_kSpec.r;
}
}   // namespace ns_BSLight_BoundWithinLightRadius
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14285be50  bsshader/BSLight.cpp:917
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSLight_GetLuminanceAtPoint {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct NiColor {
    float r, g, b;
    NiColor(const NiColor &c) : r(c.r), g(c.g), b(c.b) {}
    NiColor &operator*=(float s) {
        r *= s;
        g *= s;
        b *= s;
        return *this;
    }
};
extern const __m128 DirectX_g_XMIdentityR3, DirectX_g_XMInfinity;
static inline __m128 Dot3(__m128 a, __m128 b) {
    __m128 sum = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(sum, sum, 0x99);
    sum = _mm_add_ss(sum, yz);
    sum = _mm_add_ss(sum, _mm_shuffle_ps(yz, yz, 0x55));
    return _mm_shuffle_ps(sum, sum, 0);
}
static inline __m128 Normalize3(__m128 v) {
    __m128 length = _mm_sqrt_ps(Dot3(v, v));
    __m128 quotient = _mm_div_ps(v, length);
    return _mm_and_ps(_mm_and_ps(quotient, _mm_cmpneq_ps(length, _mm_setzero_ps())),
                      _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}
class NiLight {
  public:
    char scene[112];
    NiMatrix3 rotation;
    NiPoint3 translation;
    char transformState[92];
    unsigned flags;
    char sceneFlags[32];
    NiColor m_kDiff, m_kSpec;
    float m_fDimmer;
    char boundState[40];
    float constantAttenuation, linearAttenuation, falloff;
};
static inline float Clamp(float x) {
    if (x < 0)
        return 0;
    if (x > 1)
        return 1;
    return x;
}
class BSLight : public NiRefObject {
  public:
    float fLODDimmer, fLuminance;
    char projection[72];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fSpotParam[2];
        float fCenterAndHalfExtents[6];
    };
    NiLight *spLight;
    char lightLists[176];
    bool bPointLight;
    char lightFlags[13];
    bool bTemporary;
    unsigned kShape;
    float GetLuminanceAtPoint(const NiPoint3 &, NiLight *);
};
// src: PC_PDB_2019 0x14285be50
float BSLight::GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore) {
    NiLight *light = spLight;
    if (light == apIgnore || bTemporary || (light->flags & 1))
        return 0;
    NiColor diffuse = light->m_kDiff;
    diffuse *= light->m_fDimmer;
    float radius = light->m_kSpec.r;
    fLuminance = 1.0f;
    if (bPointLight) {
        float dx = apPoint.x - light->translation.x;
        float dy = apPoint.y - light->translation.y;
        float dz = apPoint.z - light->translation.z;
        float squared = dx * dx;
        squared += dy * dy;
        squared += dz * dz;
        float distance = sqrtf(squared);
        float factor = powf(Clamp(distance / radius), light->falloff);
        fLuminance = 1.0f - Clamp(light->constantAttenuation + light->linearAttenuation * factor);
        if (fLuminance > 0) {
            if (kShape == 5) {
                const NiPoint4 *rows = kShapeRotation.m_pEntry;
                __m128 axisY = _mm_load_ps(rows[1].m_pt);
                __m128 axisZ = _mm_load_ps(rows[2].m_pt);
                __m128 axisX = _mm_load_ps(rows[0].m_pt);
                __m128 low01 = _mm_shuffle_ps(axisX, axisY, 0x44);
                __m128 high01 = _mm_shuffle_ps(axisX, axisY, 0xee);
                __m128 low23 = _mm_shuffle_ps(axisZ, DirectX_g_XMIdentityR3, 0x44);
                __m128 high23 = _mm_shuffle_ps(axisZ, DirectX_g_XMIdentityR3, 0xee);
                NiMatrix3 transposed;
                _mm_store_ps(transposed.m_pEntry[0].m_pt, _mm_shuffle_ps(low01, low23, 0x88));
                _mm_store_ps(transposed.m_pEntry[1].m_pt, _mm_shuffle_ps(low01, low23, 0xdd));
                _mm_store_ps(transposed.m_pEntry[2].m_pt, _mm_shuffle_ps(high01, high23, 0x88));
                NiPoint3 center(fCenterAndHalfExtents[0], fCenterAndHalfExtents[1],
                                fCenterAndHalfExtents[2]);
                __declspec(align(16)) NiPoint3A klocpos;
                klocpos.x = apPoint.x - center.x;
                klocpos.y = apPoint.y - center.y;
                klocpos.z = apPoint.z - center.z;
                __m128 v = _mm_load_ps(&klocpos.x);
                __m128 xx =
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(transposed.m_pEntry[0].m_pt));
                __m128 yy = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55),
                                       *reinterpret_cast<const __m128 *>(&transposed.m_pEntry[1]));
                __m128 zz =
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(transposed.m_pEntry[2].m_pt));
                __m128 krotatedpos = _mm_add_ps(_mm_add_ps(xx, yy), zz);
                float x = krotatedpos.m128_f32[0], y = krotatedpos.m128_f32[1],
                      z = krotatedpos.m128_f32[2];
                float hx = fCenterAndHalfExtents[3], hy = fCenterAndHalfExtents[4],
                      hz = fCenterAndHalfExtents[5];
                if (x < -hx || x > hx || y < -hy || y > hy || z < -hz || z > hz)
                    fLuminance = 0;
            } else if (kShape == 6) {
                __declspec(align(16)) NiPoint3A kvect(apPoint - light->translation);
                float cosine = _mm_cvtss_f32(Dot3(Normalize3(_mm_load_ps(&kvect.x)),
                                                  _mm_load_ps(light->rotation.m_pEntry[0].m_pt)));
                float angle = cosine < 0.0f ? 0.0f : cosine;
                float cone = ((1.0f - angle) / (1.0f - fSpotParam[1]) - 1.0f) * -1.0f;
                float positive = cone > 0.0f ? cone : 0.0f;
                float weight = positive < 1.0f ? positive : 1.0f;
                // The cone falloff and the power input each have their own bounds.
                float input = 1.0f < weight ? 1.0f : weight;
                weight = powf(input < 0.0f ? 0.0f : input, fSpotParam[0]);
                fLuminance *= weight > 1.0f ? 1.0f : weight;
            } else if (kShape == 3) {
                __declspec(align(16)) NiPoint3A kvect(apPoint - light->translation);
                if (_mm_cvtss_f32(Dot3(Normalize3(_mm_load_ps(&kvect.x)),
                                       _mm_load_ps(light->rotation.m_pEntry[0].m_pt))) < 0.0f)
                    fLuminance = 0;
            }
        }
    }
    fLuminance = (diffuse.r + diffuse.g + diffuse.b) * (fLuminance / 3.0f);
    return fLuminance;
}
}   // namespace ns_BSLight_GetLuminanceAtPoint
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14285c300  bsshader/BSLight.cpp:1005
namespace ns_BSLight_GetLuminanceToBound {

struct NiLight {
    char pad0[0xa0];
    NiPoint3 kWorldTranslate;
    char pad1[0x138 - 0xa0 - sizeof(NiPoint3)];
    float fRange;
};

class BSLight {
public:
    char pad0[0x14];
    float fLuminance;
    char pad1[0xb8 - 0x18];
    NiLight* spLight;

    // src: PC_PDB_2019 0x14285c300
    float GetLuminanceToBound(NiBound* apBound);
};

// src: PC_PDB_2019 0x14285c300
float BSLight::GetLuminanceToBound(NiBound* apBound)
{
    float dx = spLight->kWorldTranslate.x - apBound->m_kCenter.x;
    float dy = spLight->kWorldTranslate.y - apBound->m_kCenter.y;
    float dz = spLight->kWorldTranslate.z - apBound->m_kCenter.z;
    float distSq = dx * dx;
    distSq = distSq + dy * dy;
    distSq = distSq + dz * dz;
    float dist = sqrtf(distSq);
    fLuminance = (dist - apBound->m_fRadius) / spLight->fRange;
    return fLuminance;
}
}   // namespace ns_BSLight_GetLuminanceToBound

// @f4 0x14285c360  bsshader/BSLight.cpp:997
namespace ns_BSLight_CalculateLuminanceToBound {
// src: PC_PDB_2019 0x14285c360



class NiLight
{
public:
    char m_unknown00[0xa0];
    NiPoint3 m_kTranslate;   // 0xa0
    char m_unknown0ac[0x8c];
    float m_fLuminance;      // 0x138
};

class BSLight
{
public:
    char m_unknown00[0xb8];
    NiLight* spLight;   // 0xb8

    float CalculateLuminanceToBound(NiBound const* apBound) const;
};

float BSLight::CalculateLuminanceToBound(NiBound const* apBound) const
{
    NiPoint3 kDelta = spLight->m_kTranslate;
    kDelta -= apBound->m_kCenter;

    float fDist = kDelta.Length();

    return (fDist - apBound->m_fRadius) / spLight->m_fLuminance;
}
}   // namespace ns_BSLight_CalculateLuminanceToBound

// @f4 0x14285c570  bsshader/BSLight.cpp:1333
namespace ns_BSLight_SetFrustumFOV {
// src: PC_PDB_2019 0x14285c570 (function name, parameter names, the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset; the stand-ins' virtual lists are
// partial: only the slots this function and its helpers reach are declared)

class NiCamera;
class NiLight;






// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    uint8_t unknown160[0x10];
};


// src: PDB 1.10.155 (members, the constructors, the size, 0x1c)
class NiFrustum
{
public:
    NiFrustum(float afLeft, float afRight, float afTop, float afBottom, float afNear, float afFar, bool abOrtho);
    NiFrustum(bool abOrtho);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PC_PDB_2019 0x141bac520 (the method and its parameter); src: PDB 1.10.155 (base, member at its offset, the size, 0x1a0)
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& arFrustum);

    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class BSLight : public NiRefObject
{
public:
    uint8_t unknown010[0x90];
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0x88];
    NiPointer<BSGeometry> spGeometry;
    uint8_t unknown150[0x20];
    uint8_t unknown170[0x3];
    bool bPortalStrict;
    uint8_t unknown174[0x1c];

    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip);
};

// src: PDB 1.10.155 (DEG_TO_RAD)
extern const float DEG_TO_RAD_BSLight;

// src: PC_PDB_2019 0x14285c570
void BSLight::SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip)
{
    float fHalfXFOV = afXFOV * 0.5f;
    float fMaxAngle = DEG_TO_RAD_BSLight * 160.0f;
    float fMinAngle = DEG_TO_RAD_BSLight;
    float fMinXFOV = fMaxAngle < fHalfXFOV ? fMaxAngle : fHalfXFOV;
    fHalfXFOV = fMinAngle > fMinXFOV ? fMinAngle : fMinXFOV;
    float fTanX = tanf(fHalfXFOV);
    float fTanY = fTanX;
    if (afYFOV > 0.0f || fabsf(afXFOV - afYFOV) > 0.001f)
    {
        float fHalfYFOV = afYFOV * 0.5f;
        fMaxAngle = fMaxAngle < fHalfYFOV ? fMaxAngle : fHalfYFOV;
        float fClampedYFOV = fMinAngle > fMaxAngle ? fMinAngle : fMaxAngle;
        fTanY = tanf(fClampedYFOV);
    }

    NiFrustum kfrustum(false);
    kfrustum = apCamera->m_kViewFrustum;
    kfrustum.m_fLeft = -fTanX;
    kfrustum.m_fBottom = -fTanY;
    kfrustum.m_fRight = fTanX;
    kfrustum.m_fTop = fTanY;
    kfrustum.m_fNear = afNearClip;
    kfrustum.m_fFar = spLight ? spLight->m_kSpec.r : afFarClip;
    apCamera->SetViewFrustum(kfrustum);
}
}   // namespace ns_BSLight_SetFrustumFOV

// @f4 0x14285d000  bsshader/BSLight.cpp:537
namespace ns_BSLight_UpdateGoboProjection {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
  NiMatrix3 Copy() const { return *this; }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class NiFrustum {
public:
  float left, right, top, bottom, nearClip, farClip;
  bool orthographic;
  void NiFrustum_ctor(bool);
  NiFrustum() { NiFrustum_ctor(false); }
};
class NiSceneObject {
public:
  virtual ~NiSceneObject();
  virtual void DeleteThis();
  long references;
  char localTransform[0x64];
  NiTransform world;
};
class NiLight : public NiSceneObject {};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
class NiCamera : public NiSceneObject {
public:
  char cameraData[0xb0];
  NiFrustum frustum;
  char cameraState[0x24];
  NiCamera() throw();
  void SetViewFrustum(const NiFrustum &);
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),size,16,true);
  }
};
template<class T> struct NiPointer {
  T *ptr;
  T *operator->() const { return ptr; }
  void operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p) _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) { long count = _InterlockedDecrement(&old->references); if (!count) old->DeleteThis(); }
    }
  }
};
namespace DirectX { struct __declspec(align(16)) XMFLOAT4X4A { float m[4][4]; }; }
class BSLight {
public:
  char lightState[0x20];
  DirectX::XMFLOAT4X4A kGoboProjection;
  NiMatrix3 kShapeRotation;
  char bPointPosition[16];
  float fSpotParam[2];
  char lightBounds[0x10];
  NiPointer<NiLight> spLight;
  char geometryState[0x90];
  NiPointer<NiCamera> spCamera;
  char projectionState[0x28];
  unsigned kShape;
  void SetFrustumFOV(float,float,NiCamera *,float,float);
  void ComputeProjection(DirectX::XMFLOAT4X4A &,const NiCamera *,const NiFrustum &,bool) const;
  void UpdateGoboProjection();
};
// src: PC_PDB_2019 0x14285d000
void BSLight::UpdateGoboProjection() {
  bool spot = kShape == 6;
  if (!spCamera.ptr) {
    spCamera = new NiCamera;
    if (spot) {
      float cosine = fSpotParam[1];
      float angle = (cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f) * 2.0f;
      SetFrustumFOV(angle, angle, spCamera.ptr, 1.0f, 256.0f);
    } else {
      NiFrustum kfrustum;
      kfrustum.orthographic = true;
      kfrustum.left = -1; kfrustum.right = 1;
      kfrustum.bottom = -1; kfrustum.top = 1;
      kfrustum.nearClip = 0; kfrustum.farClip = 1;
      spCamera->SetViewFrustum(kfrustum);
    }
  }
  if (spot) {
    spCamera->world.translate = spLight->world.translate;
    spCamera->world.rotate = spLight->world.rotate;
  } else {
    spCamera->world.translate = spLight->world.translate;
    NiMatrix3 rotation = spLight->world.rotate.Copy();
    spCamera->world.rotate = rotation;
  }
  ComputeProjection(kGoboProjection, spCamera.ptr, spCamera->frustum, !spot);
}
}   // namespace ns_BSLight_UpdateGoboProjection

// @f4 0x14285d360  bsshader/BSLight.cpp:121
namespace ns_BSLight_CreateConeGeometry {
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long references;
};
class NiBound {
public:
  NiPoint3 kCenter;
  float fRadius;
};
class __declspec(align(16)) NiLight : public NiAVObject {
public:
  char objectData[0x120 - 0x10];
  NiColor kAmb, kDiff, kSpec;
  float fDimmer;
  char reserved[8];
  NiBound ModelBound;
};
class BSGeometry : public NiAVObject {
public:
  char objectData[0x120 - 0x10];
  NiBound kModelBound;
};
class BSShaderUtil {
public:
  static BSGeometry *GenerateCone(float afRadiusNear, float afRadiusFar, float afLength,
                                  unsigned short aiSegments, NiColorA akConeColor,
                                  bool abWireframe);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~NiPointer() {
    if (ptr) {
      long count = _InterlockedDecrement(&ptr->references);
      if (!count)
        ptr->DeleteThis();
    }
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) {
        long count = _InterlockedDecrement(&old->references);
        if (!count)
          old->DeleteThis();
      }
    }
  }
};
// Q14: the game's temporary smart pointer copy, spelled out so it lives in a register.
inline bool IsNull(BSGeometry *p) {
  if (p)
    _InterlockedIncrement(&p->references);
  bool bNull = p == 0;
  if (p) {
    long count = _InterlockedDecrement(&p->references);
    if (!count)
      p->DeleteThis();
  }
  return bNull;
}
extern float DEG_TO_RAD_BSLight;
extern const NiColorA NiColorA_WHITE;
class BSLight {
public:
  char lightState[0xa4];
  float fSpotCosine;
  char lightBounds[0xb8 - 0xa8];
  NiPointer<NiLight> spLight;
  char geometryState[0x148 - 0xc0];
  NiPointer<BSGeometry> spGeometry;
  __forceinline NiPointer<BSGeometry> GetGeometry() const { return spGeometry; }
  void CreateConeGeometry();
};
// src: PC_PDB_2019 0x14285d360
void BSLight::CreateConeGeometry() {
  if (IsNull(spGeometry.ptr)) {
    float fCosine = fSpotCosine;
    float fAngle = fCosine > -1.0f ? (!(fCosine >= 1.0f) ? acosf(fCosine) : 0.0f) : 3.14159265f;
    float fHalf = fAngle * 2.0f * 0.5f;
    float fMax = DEG_TO_RAD_BSLight * 160.0f;
    float fMin = fMax < fHalf ? fMax : fHalf;
    float fClamped = DEG_TO_RAD_BSLight > fMin ? DEG_TO_RAD_BSLight : fMin;
    float fTan = tanf(fClamped);
    float fLength = spLight->kSpec.r;
    float fRadiusNear = sqrtf(fTan * fTan * 2.0f) * 1.22077f;
    float fRadiusFar = fRadiusNear * fLength;
    spGeometry = BSShaderUtil::GenerateCone(fRadiusNear, fRadiusFar, fLength, 18,
                                            NiColorA_WHITE, false);
    NiBound &rSource = spGeometry->kModelBound;
    NiBound &rDest = spLight->ModelBound;
    float fBoundRadius = rSource.fRadius;
    rDest.kCenter = rSource.kCenter;
    rDest.fRadius = fBoundRadius;
  }
}
}   // namespace ns_BSLight_CreateConeGeometry

// @f4 0x14285d4f0  bsshader/BSLight.cpp:586
namespace ns_BSLight_ParseObjectAddRadiusRec {
// src: PC_PDB_2019 0x14285d4f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset; the stand-ins' virtual lists are
// partial: only the slots this function and its helpers reach are declared)

class NiLight;
class NiNode;
class BSCullingProcess;
class BSPortalGraphEntry;
class BSLight;




// src: PDB 1.10.155 (virtual slots 0 and 2 to 6, the overload pair in descending slot order, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (the flags template: its member and GetBit, and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the mask members the code
// uses, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 0x1;
    static const unsigned __int64 ALWAYS_DRAW = 0x800;
    static const unsigned __int64 TOP_FADENODE = 0x4000;
    static const unsigned __int64 ACCUMULATED = 0x40000000000ULL;

    uint8_t unknown028[0x88];
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    uint8_t unknown160[0x10];
};



// src: PDB 1.10.155 (base, members at their offsets, GetSize and GetEffectiveSize, the size, 0x18)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, members at their offsets, GetAt and GetChildCount and their parameters, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i]; }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PC_PDB_2019 0x141cbc2b0 (the method and its parameter)
class BSPortalGraphEntry : public NiRefObject
{
public:
    uint8_t unknown010[0x138];

    friend class BSLight;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apSpace) const;
};

// src: PDB 1.10.155 (member at its offset, the size, 0x1a0)
class BSCullingProcess
{
public:
    uint8_t unknown000[0x150];
    BSPortalGraphEntry* pPortalGraphEntry;
    uint8_t unknown158[0x48];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class BSLight : public NiRefObject
{
public:
    uint8_t unknown010[0x90];
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0x88];
    NiPointer<BSGeometry> spGeometry;
    uint8_t unknown150[0x20];
    uint8_t unknown170[0x3];
    bool bPortalStrict;
    uint8_t unknown174[0x1c];

    bool BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const;
    void AddFadeNode(BSFadeNode* apFadeNode);

protected:
    void ParseObjectAddRadiusRec(NiAVObject* apObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};

// src: PDB 1.10.155 (BSMultiBoundRoom::ms_RTTI)
extern const NiRTTI BSMultiBoundRoom_ms_RTTI;
// src: PDB 1.10.155 (BSPortalSharedNode::ms_RTTI)
extern const NiRTTI BSPortalSharedNode_ms_RTTI;
extern float real_3f800000;

// src: PC_PDB_2019 0x14285d4f0
void BSLight::ParseObjectAddRadiusRec(NiAVObject* apObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (!apObject->m_uFlags.GetBit(NiAVObject::ALWAYS_DRAW))
    {
        if (!BoundWithinLightRadius(apObject->m_kWorldBound, spLight, real_3f800000))
            return;
    }

    NiNode* pkNode = apObject->IsNode();
    if (!pkNode)
        return;

    if (apCullingProcess && bPortalStrict)
    {
        if (pkNode->GetRTTI() == &BSMultiBoundRoom_ms_RTTI)
        {
            BSPortalGraphEntry* pkPortalEntry = apCullingProcess->pPortalGraphEntry; // Q14: the culling process's portal entry, kept for the bytes (the PDB lists no such local); 409 B with it, 413 B without
            if (pkPortalEntry->GetVisibilityFromMap(pkNode))
            {
                // Visible: fall through to the fade-node handling below.
            }
            else
            {
                return;
            }
        }
        else if (pkNode->GetRTTI() == &BSPortalSharedNode_ms_RTTI)
        {
            BSPortalGraphEntry* pkPortalEntry = apCullingProcess->pPortalGraphEntry; // Q14: the culling process's portal entry, kept for the bytes (the PDB lists no such local); 409 B with it, 413 B without
            if (!pkPortalEntry->GetVisibilityFromMap(pkNode))
                return;
        }
    }

    unsigned int uiIndex = 0;

    if (pkNode->m_uFlags.GetBit(NiAVObject::TOP_FADENODE))
    {
        BSFadeNode* pkFadeNode = pkNode->IsFadeNode();
        if (pkFadeNode)
        {
            AddFadeNode(pkFadeNode);
            return;
        }
    }

    for (; uiIndex < pkNode->m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiIndex);
        if (!pkChild)
            continue;

        NiTFlags<unsigned __int64, NiAVObject> kChildFlags = pkChild->m_uFlags; // Q14: the child's flags, kept for the bytes (the PDB lists no such local); 409 B with it, 410 B without
        if (!kChildFlags.GetBit(NiAVObject::ALWAYS_DRAW) && 0.0f == pkChild->m_kWorldBound.m_fRadius)
            continue;

        if (kChildFlags.GetBit(NiAVObject::APP_CULLED_MASK))
            continue;

        if (abActiveOnly && !kChildFlags.GetBit(NiAVObject::ACCUMULATED) &&
            !kChildFlags.GetBit(NiAVObject::ALWAYS_DRAW))
            continue;

        ParseObjectAddRadiusRec(pkChild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace ns_BSLight_ParseObjectAddRadiusRec
