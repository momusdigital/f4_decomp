#define NDEBUG
#include <DirectXMath.h>
using namespace DirectX;

// DirectXMath constants not in the shared symbol map, bound by address
extern const XMVECTORF32 DirectX_g_XMIdentityR0;   // g_XMIdentityR0
extern const XMVECTORF32 DirectX_g_XMIdentityR1;   // g_XMIdentityR1
extern const XMVECTORF32 DirectX_g_XMIdentityR2;   // g_XMIdentityR2
extern const XMVECTORF32 DirectX_g_XMNegateX;   // g_XMNegateX
extern const XMVECTORI32 DirectX_g_XMSelect1110;   // g_XMSelect1110

// XMMatrixTranslationFromVector, XMMatrixRotationZ and XMMatrixAffineTransformation2D (the game calls its own copy, 0x140733ff0) (DirectXMath 3.03, SSE path)
// with those constants bound by address
inline XMMATRIX MatrixTranslationFromVector(FXMVECTOR Offset)
{
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0.v;
    M.r[1] = DirectX_g_XMIdentityR1.v;
    M.r[2] = DirectX_g_XMIdentityR2.v;
    M.r[3] = XMVectorSelect( g_XMIdentityR3.v, Offset, DirectX_g_XMSelect1110.v );
    return M;
}
inline XMMATRIX MatrixRotationZ(float Angle)
{
    float    SinAngle;
    float    CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos,vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos,_MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos,DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}
inline XMMATRIX DirectX_XMMatrixAffineTransformation2D(FXMVECTOR Scaling, FXMVECTOR RotationOrigin, float Rotation, FXMVECTOR Translation)
{
    XMVECTOR VScaling        = XMVectorSelect(g_XMOne.v, Scaling, g_XMSelect1100.v);
    XMMATRIX MScaling        = XMMatrixScalingFromVector(VScaling);
    XMVECTOR VRotationOrigin = XMVectorSelect(g_XMSelect1100.v, RotationOrigin, g_XMSelect1100.v);
    XMMATRIX MRotation       = MatrixRotationZ(Rotation);
    XMVECTOR VTranslation    = XMVectorSelect(g_XMSelect1100.v, Translation,g_XMSelect1100.v);

    XMMATRIX M;
    M      = MScaling;
    M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
    M      = XMMatrixMultiply(M, MRotation);
    M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
    M.r[3] = XMVectorAdd(M.r[3], VTranslation);
    return M;
}

struct NiMatrix3 {
    XMVECTOR axes[3];
    XMMATRIX matrix() const {
        return XMMATRIX(axes[0], axes[1], axes[2], g_XMIdentityR3);
    }
};
struct BSTriShape {
    char sceneObject[0x70];
    NiMatrix3 m_kWorld;
};
class BSTempEffectGeometryDecal {
public:
    void GetXMProjection(XMMATRIX& output, XMVECTOR& direction, XMVECTOR& opposite);

    char object[0x48];
    BSTriShape* node;
    char transformData[0x20];
    NiMatrix3 basis;
    XMFLOAT3 origin, direction;
    float width, height, depth, angle;
};
// src: PC_PDB_2019 0x1407322e0
void BSTempEffectGeometryDecal::GetXMProjection(XMMATRIX& aOutModelToProj, XMVECTOR& aOutProjVec, XMVECTOR& aOutProjVecNeg) {
    const BSTempEffectGeometryDecal& projection = *this;
    XMMATRIX world = projection.node->m_kWorld.matrix();
    XMVECTOR axis = XMVector3Transform(XMLoadFloat3(&projection.direction), world);
    aOutProjVec = axis;
    aOutProjVecNeg = XMVectorNegate(axis);
    XMMATRIX local = projection.basis.matrix();
    XMMATRIX combined = XMMatrixMultiply(world, local);
    XMMATRIX spin = MatrixRotationZ(projection.angle);
    combined = XMMatrixMultiply(combined, spin);
    XMMATRIX offset = MatrixTranslationFromVector(
        XMVector3Transform(XMLoadFloat3(&projection.origin), world));
    combined = XMMatrixMultiply(offset, combined);
    XMMATRIX xmscalebias = DirectX_XMMatrixAffineTransformation2D(
        XMVectorReplicate(1.0f / (projection.width * 0.5f)), XMVectorZero(), 0.0f, XMVectorReplicate(0.5f));
    aOutModelToProj = XMMatrixMultiply(combined, xmscalebias);
}
