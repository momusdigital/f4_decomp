// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <cmath>
#include "shared/NiFrustum.h"

// @f4 0x141d216f0  bsgraphics/BSGraphicsState.cpp:306

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    union {
        __m128 r[4];
        float m[4][4];
    };
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2);
}

namespace BSGraphics {
class State {
public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                 DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                 const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                 const NiFrustum &kFrustum) const;
};

// src: PC_PDB_2019 0x141d216f0
void State::CalculateCameraViewProj(DirectX::XMMATRIX &aViewMat, DirectX::XMMATRIX &aProjMat,
                                    DirectX::XMMATRIX &aViewProjMat, const NiPoint3 &kWorldDir,
                                    const NiPoint3 &kWorldUp, const NiPoint3 &kWorldRight,
                                    const NiFrustum &kFrustum) const {
    aViewMat.m[0][0] = kWorldRight.x;
    aViewMat.m[0][1] = kWorldUp.x;
    aViewMat.m[0][2] = kWorldDir.x;
    aViewMat.m[0][3] = 0.0f;
    aViewMat.m[1][0] = kWorldRight.y;
    aViewMat.m[1][1] = kWorldUp.y;
    aViewMat.m[1][2] = kWorldDir.y;
    aViewMat.m[1][3] = 0.0f;
    aViewMat.m[2][0] = kWorldRight.z;
    aViewMat.m[2][1] = kWorldUp.z;
    aViewMat.m[2][2] = kWorldDir.z;
    aViewMat.m[2][3] = 0.0f;
    aViewMat.m[3][0] = 0.0f;
    aViewMat.m[3][1] = 0.0f;
    aViewMat.m[3][2] = 0.0f;
    aViewMat.m[3][3] = 1.0f;

    float fRmL = kFrustum.m_fRight - kFrustum.m_fLeft;
    float fRpL = kFrustum.m_fRight + kFrustum.m_fLeft;
    float fTmB = kFrustum.m_fTop - kFrustum.m_fBottom;
    float fTpB = kFrustum.m_fTop + kFrustum.m_fBottom;
    float fInvFmN = 1.0f / (kFrustum.m_fFar - kFrustum.m_fNear);

    if (kFrustum.m_bOrtho) {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = 0.0f;
        aProjMat.m[3][0] = -fRpL / fRmL;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = 0.0f;
        aProjMat.m[3][1] = -fTpB / fTmB;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 0.0f;
        aProjMat.m[3][3] = 1.0f;
    } else {
        aProjMat.m[0][0] = 2.0f / fRmL;
        aProjMat.m[1][0] = 0.0f;
        aProjMat.m[2][0] = -fRpL / fRmL;
        aProjMat.m[3][0] = 0.0f;
        aProjMat.m[0][1] = 0.0f;
        aProjMat.m[1][1] = 2.0f / fTmB;
        aProjMat.m[2][1] = -fTpB / fTmB;
        aProjMat.m[3][1] = 0.0f;
        aProjMat.m[0][2] = 0.0f;
        aProjMat.m[1][2] = 0.0f;
        aProjMat.m[2][2] = kFrustum.m_fFar * fInvFmN;
        aProjMat.m[3][2] = -(kFrustum.m_fNear * kFrustum.m_fFar * fInvFmN);
        aProjMat.m[0][3] = 0.0f;
        aProjMat.m[1][3] = 0.0f;
        aProjMat.m[2][3] = 1.0f;
        aProjMat.m[3][3] = 0.0f;
    }

    aViewProjMat = DirectX::XMMatrixMultiply(aViewMat, aProjMat);
}
}

// @f4 0x141d22af0  bsgraphics/BSGraphicsState.cpp:475
// Radical inverse (van der Corput) of index in the given base.
float BSGraphics_State_Halton(float base, float index)
{
    float result = 0.0f;
    float step = 1.0f / base;
    float scale = step;
    while (index > 0.0f)
    {
        result += fmodf(index, base) * scale;
        index = floorf(index * step);
        scale *= step;
    }
    return result;
}

// @f4 0x141d22bd0  bsgraphics/BSGraphicsState.cpp:178
struct CameraPoint {
    float x, y, z;
    CameraPoint& operator=(const CameraPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct CameraAxis {
    float x, y, z, w;
    CameraPoint point() const {
        CameraPoint result = {x, y, z};
        return result;
    }
    __m128 direction() const { return _mm_setr_ps(x, y, z, 0.0f); }
};
struct CameraFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
struct Camera {
    char nodeState[0x70];
    CameraAxis rotation[3];
    CameraPoint position;
    char transformState[0x160 - 0xac];
    CameraFrustum frustum;
};
struct Matrix {
    __m128 row[4];
    Matrix& operator=(const Matrix& other) {
        row[0] = other.row[0];
        row[1] = other.row[1];
        row[2] = other.row[2];
        row[3] = other.row[3];
        return *this;
    }
};
struct CameraState {
    float viewport[4], depthRange[2];
    __m128 up, right, direction;
    Matrix view, projection, viewProjection, unjittered;
    Matrix currentUnjittered, previousUnjittered, inverseFirstPerson;
    CameraPoint posAdjust, currentPosAdjust, previousPosAdjust;
    const Camera* referenceCamera;
    bool useJitter;
};
struct GraphicsState {
    unsigned frame;
    float offsetX, offsetY;
    char frameState[0x78 - 12];
    unsigned width, height;
    char screenState[0xa8 - 0x80];
    unsigned taaState;
};
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern Matrix DirectX_XMMatrixMultiply(const Matrix&, const Matrix&);
extern void BSGraphics_State_CalculateCameraViewProj(GraphicsState*, Matrix&, Matrix&, Matrix&, const CameraPoint&,
                          const CameraPoint&, const CameraPoint&, const CameraFrustum&);

// src: reasoned from the graphics camera state fields and temporal jitter update.
void UpdateCameraState(GraphicsState* state, CameraState& arCameraStateData, const Camera& apCamera, bool aAddJitter) {
    arCameraStateData.up = apCamera.rotation[1].direction();
    arCameraStateData.right = apCamera.rotation[2].direction();
    arCameraStateData.direction = apCamera.rotation[0].direction();
    BSGraphics_State_CalculateCameraViewProj(state, arCameraStateData.view, arCameraStateData.projection, arCameraStateData.viewProjection,
                  apCamera.rotation[0].point(), apCamera.rotation[1].point(),
                  apCamera.rotation[2].point(), apCamera.frustum);
    arCameraStateData.unjittered = arCameraStateData.viewProjection;
    if (state->taaState && aAddJitter) {
        Matrix shift = {{DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2,
                         _mm_set_ps(1.0f, 0.0f,
                                    (float(state->height) / floorf(float(state->height) * BSGraphics_gRenderTargetManager_fDynamicHeightRatio)) * state->offsetY,
                                    (float(state->width) / floorf(float(state->width) * BSGraphics_gRenderTargetManager_fDynamicWidthRatio)) * state->offsetX)}};
        arCameraStateData.projection = DirectX_XMMatrixMultiply(arCameraStateData.projection, shift);
        arCameraStateData.viewProjection = DirectX_XMMatrixMultiply(arCameraStateData.view, arCameraStateData.projection);
    }
    arCameraStateData.posAdjust = apCamera.position;
    arCameraStateData.referenceCamera = &apCamera;
    arCameraStateData.useJitter = aAddJitter;
}

// @f4 0x142af67e0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSGraphicsState;

void init_ISQRT_ADDITIVE_CONSTANT_BSGraphicsState()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSGraphicsState = result;
}

// @f4 0x142af6800  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float ISQRT_FACTOR_BSGraphicsState;

void init_ISQRT_FACTOR_BSGraphicsState()
{
    const float exponentBase = 0.9590659737586975f;
    const float scale = 1.000311017036438f;
    ISQRT_FACTOR_BSGraphicsState = (-0.5f / (sqrtf(exponentBase) * exponentBase)) * scale;
}
