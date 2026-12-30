// Functions of bsshader/BSShaderUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <xmmintrin.h>
#include <math.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "NiExtraData.h"
#include "types/NiCollisionObject.h"
#include "types/BSCullingProcess.h"
#include "types/NiTimeController.h"
#include "types/NiVisibleArray.h"

// @f4 0x14281cea0  bsshader/BSShaderUtil.cpp:2579
namespace ns_BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector {
extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN;
extern const __m128 DirectX_g_XMMask3;
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];


struct AlignedDirection {
    union {
        __declspec(align(16)) float xyz[3];
        float lanes[4];
    };
    static AlignedDirection fromXYZ(float x, float y, float z) {
        AlignedDirection v;
        v.xyz[0] = x;
        v.xyz[1] = y;
        v.xyz[2] = z;
        return v;
    }
    __m128 load() const { return _mm_load_ps(lanes); }
    void store(__m128 v) { _mm_store_ps(lanes, v); }
};

struct NiTransform {
    __m128 rows[4];
};

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

static inline __m128 lengthSquared(__m128 v) {
    PackedFloat4 squares = _mm_mul_ps(v, v);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return permute<0>(sum);
}

static inline __m128 normalize3(const __m128& zero, PackedFloat4 v) {
    PackedFloat4 square = lengthSquared(v);
    __m128 length = _mm_sqrt_ps(square);
    __m128 unit = _mm_div_ps(v, length);
    __m128 nonzero = _mm_cmpneq_ps(length, zero);
    __m128 finite = _mm_cmpneq_ps(square, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    return _mm_or_ps(_mm_and_ps(unit, finite), _mm_andnot_ps(finite, DirectX_g_XMQNaN));
}

static inline __m128 cross3(const __m128& b, const __m128& a) {
    __m128 byzx = _mm_shuffle_ps(b, b, 0xc9);
    __m128 azxy = _mm_shuffle_ps(a, a, 0xd2);
    __m128 positive = _mm_mul_ps(byzx, azxy);
    __m128 negative = _mm_mul_ps(_mm_shuffle_ps(byzx, byzx, 0xc9), _mm_shuffle_ps(azxy, azxy, 0xd2));
    return _mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3);
}

static inline __m128 transformRow(const __m128& row, __m128 x, __m128 y, __m128 z, __m128 w) {
    __m128 ww = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xff), w);
    __m128 xw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), x);
    __m128 zw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), z);
    __m128 yw = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), y);
    return _mm_add_ps(_mm_add_ps(ww, yw), _mm_add_ps(zw, xw));
}

static inline __m128 unitDirection(const __m128& zero, PackedFloat4 direction) {
    PackedFloat4 length = _mm_sqrt_ps(lengthSquared(direction));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    __m128 nonzero = _mm_cmpneq_ps(length, zero);
    return _mm_and_ps(finite, _mm_and_ps(nonzero, unit));
}

NiTransform BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector(const NiPoint3& avWorldVec, const NiTransform& aObjectWorldTrans) {
    const __m128 zero = _mm_setzero_ps();
    AlignedDirection seed = AlignedDirection::fromXYZ(avWorldVec.x, avWorldVec.y, avWorldVec.z);
    PackedFloat4 n = unitDirection(zero, seed.load());
    float x = _mm_cvtss_f32(n);
    float y = _mm_cvtss_f32(_mm_shuffle_ps(n, n, 0x55));
    float z = _mm_cvtss_f32(_mm_shuffle_ps(n, n, 0xaa));
    float ax = fabsf(x), ay = fabsf(y), az = fabsf(z);
    if (!(ax > ay) && !(ax > az)) {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(0, -z, y);
        seed.store(perpendicular.load());
    } else if (!(ay > ax) && !(ay > az)) {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(-z, 0, x);
        seed.store(perpendicular.load());
    } else {
        AlignedDirection perpendicular = AlignedDirection::fromXYZ(-y, x, 0);
        seed.store(perpendicular.load());
    }
    PackedFloat4 w = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 direction = _mm_load_ps(n.value.m128_f32);
    __m128 xyzMask = _mm_load_ps(DirectX_g_XMMask3.m128_f32);
    PackedFloat4 axis = _mm_and_ps(direction, xyzMask);
    axis = normalize3(zero, axis);
    __m128 side = normalize3(zero, cross3(axis, n));
    __m128 up = normalize3(zero, cross3(side, n));
    NiTransform result;
    result.rows[0] = transformRow(aObjectWorldTrans.rows[0], up, side, n, w);
    result.rows[1] = transformRow(aObjectWorldTrans.rows[1], up, side, n, w);
    result.rows[2] = transformRow(aObjectWorldTrans.rows[2], up, side, n, w);
    result.rows[3] = transformRow(aObjectWorldTrans.rows[3], up, side, n, w);
    return result;
}
}   // namespace ns_BSShaderUtil_GenerateWorldSpaceProjectionFromWorldSpaceVector

// @f4 0x1428201f0  bsshader/BSShaderUtil.cpp:2973
namespace ns_BSShaderUtil_SetCameraFOV_BSSceneGraph {
// src: Project scene object declarations. Unnamed virtuals preserve the inherited slot order.
class NiObject : public NiRefObject
{
public:
    virtual const struct NiRTTI* GetRTTI() const;
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
};

class NiNode;
class NiCamera;

// src: Project scene object declarations for the named object base.
class NiObjectNET : public NiObject
{
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
    uint16_t m_usExtraDataSize;
    uint16_t m_usMaxSize;
};

// src: Inferred update parameters for NiAVObject::Update.
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pUpdateContext(0), uiFlags(0) {}

    float fTime;
    NiCamera* pCamera;
    void* pUpdateContext;
    unsigned int uiFlags;
};


// src: Project scene object declarations and PC_PDB_2019 NiCamera base.
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& updateData);
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();

private:
    NiNode* m_pkParent;
    NiCollisionObject* m_spCollisionObject;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    uint64_t m_uiFlags;
};

// src: PC_PDB_2019 BSSceneGraph base and project child array layout.
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void UnresolvedSlot48();
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);
    virtual void UnresolvedSlot50();
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detached);
    virtual void UnresolvedSlot52();
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& previous);
    virtual void UnresolvedSlot54();

private:
    // src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject>> symbols.
    class ChildArray
    {
    public:
        virtual ~ChildArray();

        NiPointer<NiAVObject>* m_pBase;
        uint16_t m_usMaxSize;
        uint16_t m_usSize;
        uint16_t m_usEffectiveSize;
        uint16_t m_usGrowBy;
    } m_kChildren;
};

// src: PC_PDB_2019 BSSceneGraph fields.
class BSSceneGraph : public NiNode
{
public:
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    virtual void UnresolvedSlot58();
    virtual void UnresolvedSlot59();
    virtual void UnresolvedSlot60();
    virtual void UnresolvedSlot61();
    virtual void UnresolvedSlot62();
    virtual void UnresolvedSlot63();
    virtual void UnresolvedSlot64();
    virtual void UnresolvedSlot65();
    virtual void UnresolvedSlot66();
    virtual float GetFarDistance();  // src: PC_PDB_2019 SceneGraph override
    virtual float GetNearDistance(); // src: reasoned counterpart to GetFarDistance

    NiPointer<NiCamera> spCamera;
    NiVisibleArray* pVisArray;
    BSCullingProcess* pCuller;
    bool bMenuSceneGraph;
    float fCurrentFOV;
};

// src: Gamebryo frustum and camera viewport conventions.
class NiFrustum
{
public:
    explicit NiFrustum(bool orthographic);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Project viewport rectangle declaration.
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 NiCamera fields.
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& frustum);
    void SetViewPort(const NiRect<float>& viewport) { m_kPort = viewport; }

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
};

static_assert(sizeof(NiAVObject) == 288, "NiAVObject layout");
static_assert(sizeof(NiNode) == 320, "NiNode layout");
static_assert(sizeof(NiFrustum) == 28, "NiFrustum layout");
static_assert(sizeof(NiCamera) == 416, "NiCamera layout");
static_assert(sizeof(BSSceneGraph) == 352, "BSSceneGraph layout");

// src: PC_PDB_2019 BSShaderUtil.
class BSShaderUtil
{
public:
    static void SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool abForce,
                             NiCamera* apCamera, bool abSetLODMult);
};

extern const float DEG_TO_RAD_BSShaderUtil; // src: PC_PDB_2019 DEG_TO_RAD
extern const float fDefaultFOV_uValue_str; // Reference FOV for LOD adjustment.
extern unsigned int BSGraphics_gRenderTargetManager; // src: reasoned screen width
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight; // src: reasoned screen height
extern int count_BSShaderUtil; // src: PC_PDB_2019 frustum counter
extern int count_BSShaderUtil_BSShaderUtil_SetCameraFOV_BSSceneGraph; // src: PC_PDB_2019 frustum counter

// src: PC_PDB_2019 0x1428201f0
void BSShaderUtil::SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool abForce,
                               NiCamera* apCamera, bool abSetLODMult)
{
    NiCamera* camera = apCamera;
    if (!apCamera)
    {
        camera = apSceneGraph->spCamera;
        // A cached projection can still need its LOD multiplier refreshed.
        if (!abForce && afFOV == apSceneGraph->fCurrentFOV)
        {
            if (abSetLODMult)
                camera->m_fLODAdjust = afFOV / fDefaultFOV_uValue_str;
            return;
        }
        apSceneGraph->fCurrentFOV = afFOV;
    }

    const float halfAngle = afFOV * DEG_TO_RAD_BSShaderUtil * 0.5f;
    NiFrustum fr(false);
    fr.m_fFar = apSceneGraph->GetFarDistance();
    fr.m_fNear = apSceneGraph->GetNearDistance();

    const NiRect<float> viewport = { 0.0f, 1.0f, 1.0f, 0.0f };

    camera->m_fMaxFarNearRatio = fr.m_fFar / fr.m_fNear;

    camera->SetViewPort(viewport);
    const NiRect<float>* __restrict port = &camera->m_kPort;
    const NiRect<float>& view = *port;
    float scale;
    const float screenWidth = static_cast<float>(BSGraphics_gRenderTargetManager);
    const float screenHeight = static_cast<float>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_0_uiHeight);
    const float viewportHeight = view.m_top - view.m_bottom;
    float height;
    float width;

    // Q14: Both cameras use the same pixel extents. Keeping the explicit and
    // scene camera paths separate preserves the order of the viewport calculations.
    if (apCamera)
    {
        height = viewportHeight * screenHeight;
        width = screenWidth * (view.m_right - view.m_left);
    }
    else
    {
        height = viewportHeight * screenHeight;
        width = screenWidth * (view.m_right - view.m_left);
    }

    const float heightOverWidth = height / width;
    if (apSceneGraph->bMenuSceneGraph && !apCamera)
        scale = 1.0f;
    else
        scale = 0.5625f / heightOverWidth;

    // Q14: Preserve the multiplication order for the vertical extent.
    const float tangent = tanf(halfAngle);
    const float horizontal = tangent * scale;
    fr.m_fLeft = -horizontal;
    fr.m_fRight = horizontal;
    const float vertical = scale * (tangent * heightOverWidth);
    fr.m_fBottom = -vertical;
    fr.m_fTop = vertical;

    if (1.0f > fr.m_fLeft && fr.m_fLeft > -1.0f)
        ++count_BSShaderUtil;
    else
        ++count_BSShaderUtil_BSShaderUtil_SetCameraFOV_BSSceneGraph;

    camera->SetViewFrustum(fr);
    NiUpdateData UpdateData;
    camera->Update(UpdateData);

    if (abSetLODMult)
        camera->m_fLODAdjust = afFOV / fDefaultFOV_uValue_str;
}
}   // namespace ns_BSShaderUtil_SetCameraFOV_BSSceneGraph
