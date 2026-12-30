// Functions of shared/misc/LocalMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/BSTPointDefaultOps.h"
#include "shared/BSTPoint2.h"
#include "shared/InputEvent.h"
#include "shared/BSInputEventUser.h"

// @f4 0x1401ddf10  shared/misc/LocalMap.cpp:134
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


namespace DirectX { void XMScalarSinCos(float*, float*, float); }

class NiCamera;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiFrustum {
public:
    NiFrustum(bool bOrtho);
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

class NiAVObject : public NiRefObject {
public:
    // Inherited from NiObjectNET.
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject {};
class NiCamera : public NiAVObject {
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
};

template<class T, class Ops> struct BSTPoint3 { T x, y, z; };
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCount> class BSTSmartPointer {
public:
    T* pPtr;
};
class TESCameraState;
typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> CameraStatePtr;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& aspRoot);
    BSTPoint2<float, BSTPointDefaultOps<float> > RotationInput;
    BSTPoint3<float, BSTPointDefaultOps<float> > TranslationInput;
    float fZoomInput;
    NiPointer<NiNode> spCameraRoot;
    CameraStatePtr spCurrentState;
    bool bEnabled;
};

class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;


class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted {
public:
    virtual void Begin();
    virtual void End();
    virtual void Update(CameraStatePtr&);
    TESCamera& rCamera;
    unsigned uiID;
};

class LocalMapCamera : public TESCamera {
public:
    class DefaultState : public TESCameraState {
    public:
        void Update(CameraStatePtr&) override;
        NiPoint3 InitialPosition;
        NiPoint3 Translation;
        float fZoom;
        float fMinFrustumHalfWidth;
        float fMinFrustumHalfHeight;
    };

    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    BSTSmartPointer<DefaultState, BSTSmartPointerIntrusiveRefCount> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

extern const float fLocalCameraFarPlane;  // fLocalCameraFarPlane
extern const float real_42c80000;  // 100.0f

// Q14: Our inline version of XMMatrixRotationZ uses the shared vector constants.
extern const __m128 DirectX_g_XMNegateX;  // g_XMNegateX
extern const __m128 DirectX_g_XMIdentityR2;  // g_XMIdentityR2
struct RotationRows { __m128 r[4]; };
static __forceinline RotationRows RotationAboutZ(float angle) {
    RotationRows M;
    float s, c;
    DirectX::XMScalarSinCos(&s, &c, angle);
    __m128 vCos = _mm_unpacklo_ps(_mm_set_ss(c), _mm_set_ss(s));
    __m128 vSin = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateX);
    M.r[0] = vCos;
    M.r[1] = vSin;
    M.r[2] = DirectX_g_XMIdentityR2;
    // Q14: Return the full homogeneous rotation. NiMatrix3 uses only rows 0 to 2,
    // as in the rotation at 0x140d78420.
    M.r[3] = _mm_set_ps(1, 0, 0, 0);
    return M;
}

// Q14: Our inline spelling of NiMatrix3::MultiplyTranspose. Read all three
// coordinates before assigning the result so the input can alias it.
static __forceinline void MultiplyTranspose(const NiMatrix3& mat, const NiPoint3& pt, NiPoint3& result) {
    float x = mat.m_pEntry[0].v.x * pt.x + mat.m_pEntry[0].v.y * pt.y + mat.m_pEntry[0].v.z * pt.z;
    float y = mat.m_pEntry[1].v.x * pt.x + mat.m_pEntry[1].v.y * pt.y + mat.m_pEntry[1].v.z * pt.z;
    float z = mat.m_pEntry[2].v.x * pt.x + mat.m_pEntry[2].v.y * pt.y + mat.m_pEntry[2].v.z * pt.z;
    result.x = x;
    result.y = y;
    result.z = z;
}

// src: PC_PDB_2019 0x1401ddf10
void LocalMapCamera::DefaultState::Update(CameraStatePtr& __formal) {
    NiPointer<NiNode> spcameraRoot;
    if (rCamera.GetCameraRoot(spcameraRoot)) {
        LocalMapCamera* cam = static_cast<LocalMapCamera*>(&rCamera);
        // Q14: Stage the rotation by value and store the three rows in order.
        NiMatrix3 northRotation;
        RotationRows M = RotationAboutZ(-cam->fZRotation);
        _mm_store_ps(northRotation.m_pEntry[0].m_pt, M.r[0]);
        _mm_store_ps(northRotation.m_pEntry[1].m_pt, M.r[1]);
        _mm_store_ps(northRotation.m_pEntry[2].m_pt, M.r[2]);

        // The register locals have our names. The four corners rotate in place.
        // Q14: Bind the camera input and maximum extent before building the corners.
        const BSTPoint3<float, BSTPointDefaultOps<float> >& cameraDelta = cam->TranslationInput;
        const NiPoint3& maxExt = cam->MaxExtent;
        // Q14: Start at the maximum corner, step down in Y and test both maxima before both minima.
        NiPoint3 kMin(FLT_MAX, FLT_MAX, 0);
        NiPoint3 kMax(-FLT_MAX, -FLT_MAX, 0);
        NiPoint3 rotatedExtents[4] = {
            NiPoint3(maxExt.x, maxExt.y, 0),
            NiPoint3(maxExt.x, cam->MinExtent.y, 0),
            NiPoint3(cam->MinExtent.x, cam->MinExtent.y, 0),
            NiPoint3(cam->MinExtent.x, maxExt.y, 0)};
        for (int i = 0; i < 4; ++i) {
            NiPoint3& p = rotatedExtents[i];
            MultiplyTranspose(northRotation, p, p);
            if (kMax.x <= p.x) kMax.x = p.x;
            if (kMax.y <= p.y) kMax.y = p.y;
            if (kMin.x >= p.x) kMin.x = p.x;
            if (kMin.y >= p.y) kMin.y = p.y;
        }

        // Q14: Bind the minimum height before zoom. Clamp zoom first, then halve X and Y.
        const float& minHeight = fMinFrustumHalfHeight;
        float z = fZoom + cam->fZoomInput;
        if (z > 1.0f) z = 1.0f;
        else if (z < 0.0f) z = 0.0f;
        fZoom = z;
        float halfX = (kMax.x - kMin.x) * 0.5f;
        float halfY = (kMax.y - kMin.y) * 0.5f;
        float slack = halfX - fMinFrustumHalfWidth;
        if (slack < 0.0f) slack = 0.0f;
        float halfWidth = (1.0f - fZoom) * slack + fMinFrustumHalfWidth;
        float aspect = minHeight != 0.0f && fMinFrustumHalfWidth != 0.0f
            ? minHeight / fMinFrustumHalfWidth : 1.0f;

        // Q14: Scale a copy and accumulate the rotated offset by component.
        NiPoint3 inputDelta(cameraDelta.x, cameraDelta.y, cameraDelta.z);
        if (fMinFrustumHalfWidth != 0.0f) {
            float inputScale = halfWidth / fMinFrustumHalfWidth;
            inputDelta = inputDelta * inputScale;
        }
        NiPoint3 offset = northRotation * inputDelta;
        Translation.x += offset.x;
        Translation.y += offset.y;
        Translation.z += offset.z;

        // Q14: Set right before left. Use a separate half height and the shared near plane.
        NiFrustum frustum(false);
        frustum.m_fRight = halfWidth;
        frustum.m_fLeft = -halfWidth;
        float halfHeight = aspect * halfWidth;
        frustum.m_fTop = halfHeight;
        frustum.m_fBottom = -halfHeight;
        frustum.m_fNear = real_42c80000;
        frustum.m_fFar = maxExt.z - cam->MinExtent.z + fLocalCameraFarPlane;
        frustum.m_bOrtho = true;
        cam->spCamera->SetViewFrustum(frustum);

        // Q14: Subtract each plane in place before clamping the available span.
        halfX -= frustum.m_fRight;
        float spanX = halfX > 0 ? halfX : 0;
        halfY -= frustum.m_fTop;
        float spanY = halfY > 0 ? halfY : 0;

        // Q14: Bind the ceiling before the midpoint. Scale the sum on the left
        // and subtract the center in place before naming the X and Y pan limits.
        const float& ceiling = maxExt.z;
        NiPoint3 center = 0.5f * (kMax + kMin);
        NiPoint3 initial;
        MultiplyTranspose(northRotation, InitialPosition, initial);
        initial -= center;
        float offsetX = initial.x, offsetY = initial.y;
        NiPoint3 pan;
        MultiplyTranspose(northRotation, Translation, pan);
        float maxPanX = spanX - offsetX, minPanX = -spanX - offsetX;
        if (pan.x > maxPanX) pan.x = maxPanX;
        else if (pan.x < minPanX) pan.x = minPanX;
        float maxPanY = spanY - offsetY, minPanY = -spanY - offsetY;
        if (pan.y > maxPanY) pan.y = maxPanY;
        else if (pan.y < minPanY) pan.y = minPanY;
        Translation = northRotation * pan;

        // Q14: Cache the root, add translation first and set the height with a literal clearance.
        NiNode* root = spcameraRoot;
        NiPoint3 position = Translation + InitialPosition;
        position.z = ceiling + 100.0f;
        root->m_kLocal.m_Translate = position;
        NiUpdateData updateData;
        spcameraRoot->Update(updateData);
    }
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
