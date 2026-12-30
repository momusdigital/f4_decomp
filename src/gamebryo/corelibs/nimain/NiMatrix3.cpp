// Functions of gamebryo/corelibs/nimain/NiMatrix3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b90bc0  gamebryo/corelibs/nimain/NiMatrix3.cpp:1176
namespace ns_NiMatrix3_SlowToEulerAngleXYZ {
class NiPoint4
{
public:
    float x, y, z, w;
};
extern const float NI_HALF_PI_NiMatrix3;
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    bool SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const;
};

// src: PC_PDB_2019 0x141b90bc0
bool NiMatrix3::SlowToEulerAngleXYZ(NiPoint3& aOutAngle) const
{
    const float halfPi = NI_HALF_PI_NiMatrix3;
    float angle;
    if (m_pEntry[2].x > -1.0f)
    {
        if (!(m_pEntry[2].x >= 1.0f))
            angle = asinf(m_pEntry[2].x);
        else
            angle = halfPi;
    }
    else
        angle = -halfPi;
    aOutAngle.y = -angle;
    if (!(aOutAngle.y > halfPi))
    {
        if (aOutAngle.y >= -halfPi)
        {
            aOutAngle.x = -atan2f(-m_pEntry[2].y, m_pEntry[2].z);
            aOutAngle.z = -atan2f(-m_pEntry[1].x, m_pEntry[0].x);
            return true;
        }
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = atan2f(x, y);
    }
    else
    {
        const float y = m_pEntry[1].y;
        const float x = m_pEntry[0].y;
        aOutAngle.z = 0.0f;
        aOutAngle.x = -atan2f(x, y);
    }
    return false;
}
}   // namespace ns_NiMatrix3_SlowToEulerAngleXYZ

// @f4 0x141b90da0  gamebryo/corelibs/nimain/NiMatrix3.cpp:1023
namespace ns_NiMatrix3_FromEulerAnglesXYZ {
class NiMatrix3
{
public:
    void FromEulerAnglesXYZ(float x, float y, float z);

private:
    DirectX::XMVECTOR columns[3];
};

// src: PC_PDB_2019 0x141b90da0
void NiMatrix3::FromEulerAnglesXYZ(float x, float y, float fZAngle)
{
    using DirectX::XMMATRIX;
    using DirectX::XMVECTOR;

    const XMVECTOR basisX = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    const XMVECTOR basisY = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    const XMVECTOR basisZ = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    const XMVECTOR basisW = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

    float sinX, cosX;
    DirectX::XMScalarSinCos(&sinX, &cosX, -x);
    const XMVECTOR xColY = _mm_shuffle_ps(_mm_set_ss(cosX), _mm_set_ss(sinX), _MM_SHUFFLE(3, 0, 0, 3));
    const XMVECTOR xColZ = _mm_mul_ps(_mm_shuffle_ps(xColY, xColY, _MM_SHUFFLE(3, 1, 2, 0)),
                                     _mm_setr_ps(1.0f, -1.0f, 1.0f, 1.0f));
    XMMATRIX rotationX;
    rotationX.r[0] = basisX;
    rotationX.r[1] = xColY;
    rotationX.r[2] = xColZ;
    rotationX.r[3] = basisW;

    float sinY, cosY;
    DirectX::XMScalarSinCos(&sinY, &cosY, -y);
    const XMVECTOR ySin = _mm_set_ss(sinY);
    const XMVECTOR yCos = _mm_set_ss(cosY);
    const XMVECTOR yColZ = _mm_shuffle_ps(ySin, yCos, _MM_SHUFFLE(3, 0, 3, 0));
    const XMVECTOR yColX = _mm_mul_ps(_mm_shuffle_ps(yColZ, yColZ, _MM_SHUFFLE(3, 0, 1, 2)),
                                     _mm_setr_ps(1.0f, 1.0f, -1.0f, 1.0f));
    XMMATRIX rotationY;
    rotationY.r[2] = yColZ;
    rotationY.r[1] = basisY;
    rotationY.r[0] = yColX;
    rotationY.r[3] = basisW;

    float sinZ, cosZ;
    DirectX::XMScalarSinCos(&sinZ, &cosZ, -fZAngle);
    const XMVECTOR zColX = _mm_unpacklo_ps(_mm_set_ss(cosZ), _mm_set_ss(sinZ));
    const XMVECTOR zColY = _mm_mul_ps(_mm_shuffle_ps(zColX, zColX, _MM_SHUFFLE(3, 2, 0, 1)),
                                     _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    XMMATRIX rotationZ;
    rotationZ.r[0] = zColX;
    rotationZ.r[1] = zColY;
    rotationZ.r[2] = basisZ;
    rotationZ.r[3] = basisW;

    // DirectX uses row vectors; the three result rows become this matrix's columns.
    const XMMATRIX rotationYZ = DirectX::XMMatrixMultiply(rotationZ, rotationY);
    const XMMATRIX rotationXYZ = DirectX::XMMatrixMultiply(rotationYZ, rotationX);
    columns[0] = rotationXYZ.r[0];
    columns[1] = rotationXYZ.r[1];
    columns[2] = rotationXYZ.r[2];
}
}   // namespace ns_NiMatrix3_FromEulerAnglesXYZ

// @f4 0x141b91340  gamebryo/corelibs/nimain/NiMatrix3.cpp:1057
namespace ns_NiMatrix3_FromEulerAnglesYXZ {
class NiMatrix3
{
public:
    void FromEulerAnglesYXZ(float y, float x, float z);

private:
    DirectX::XMVECTOR columns[3];
};

// src: PC_PDB_2019 0x141b91340
void NiMatrix3::FromEulerAnglesYXZ(float y, float x, float fZAngle)
{
    using DirectX::XMMATRIX;
    using DirectX::XMVECTOR;

    const XMVECTOR basisX = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    const XMVECTOR basisY = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    const XMVECTOR basisZ = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    const XMVECTOR basisW = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

    float sinX, cosX;
    DirectX::XMScalarSinCos(&sinX, &cosX, -x);
    const XMVECTOR xColY = _mm_shuffle_ps(_mm_set_ss(cosX), _mm_set_ss(sinX), _MM_SHUFFLE(3, 0, 0, 3));
    const XMVECTOR xColZ = _mm_mul_ps(_mm_shuffle_ps(xColY, xColY, _MM_SHUFFLE(3, 1, 2, 0)),
                                     _mm_setr_ps(1.0f, -1.0f, 1.0f, 1.0f));
    XMMATRIX rotationX;
    rotationX.r[0] = basisX;
    rotationX.r[1] = xColY;
    rotationX.r[2] = xColZ;
    rotationX.r[3] = basisW;

    float sinY, cosY;
    DirectX::XMScalarSinCos(&sinY, &cosY, -y);
    const XMVECTOR ySin = _mm_set_ss(sinY);
    const XMVECTOR yCos = _mm_set_ss(cosY);
    const XMVECTOR yColZ = _mm_shuffle_ps(ySin, yCos, _MM_SHUFFLE(3, 0, 3, 0));
    const XMVECTOR yColX = _mm_mul_ps(_mm_shuffle_ps(yColZ, yColZ, _MM_SHUFFLE(3, 0, 1, 2)),
                                     _mm_setr_ps(1.0f, 1.0f, -1.0f, 1.0f));
    XMMATRIX rotationY;
    rotationY.r[2] = yColZ;
    rotationY.r[1] = basisY;
    rotationY.r[0] = yColX;
    rotationY.r[3] = basisW;

    float sinZ, cosZ;
    DirectX::XMScalarSinCos(&sinZ, &cosZ, -fZAngle);
    const XMVECTOR zColX = _mm_unpacklo_ps(_mm_set_ss(cosZ), _mm_set_ss(sinZ));
    const XMVECTOR zColY = _mm_mul_ps(_mm_shuffle_ps(zColX, zColX, _MM_SHUFFLE(3, 2, 0, 1)),
                                     _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    XMMATRIX rotationZ;
    rotationZ.r[0] = zColX;
    rotationZ.r[1] = zColY;
    rotationZ.r[2] = basisZ;
    rotationZ.r[3] = basisW;

    // DirectX uses row vectors; the three result rows become this matrix's columns.
    const XMMATRIX rotationZX = DirectX::XMMatrixMultiply(rotationZ, rotationX);
    const XMMATRIX rotationYXZ = DirectX::XMMatrixMultiply(rotationZX, rotationY);
    columns[0] = rotationYXZ.r[0];
    columns[1] = rotationYXZ.r[1];
    columns[2] = rotationYXZ.r[2];
}
}   // namespace ns_NiMatrix3_FromEulerAnglesYXZ

// @f4 0x141b91600  gamebryo/corelibs/nimain/NiMatrix3.cpp:1074
namespace ns_NiMatrix3_FromEulerAnglesYZX {
// Subset of DirectXMath (SSE path) used by the engine's NiMatrix3 Euler-angle setter.
namespace DirectX
{
typedef __m128 XMVECTOR;

struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 g_XMIdentityR3;
}

// DirectXMath constants without a name in the map
extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR0;  // g_XMIdentityR0
extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR1;  // g_XMIdentityR1
extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR2;  // g_XMIdentityR2
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateX;  // g_XMNegateX
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateY;  // g_XMNegateY
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateZ;  // g_XMNegateZ

namespace DirectX
{
inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
{
    // Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
    float quotient = 0.159154943f * Value;
    if (Value >= 0.0f)
    {
        quotient = static_cast<float>(static_cast<int>(quotient + 0.5f));
    }
    else
    {
        quotient = static_cast<float>(static_cast<int>(quotient - 0.5f));
    }
    float y = Value - 6.283185307f * quotient;

    // Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
    float sign;
    if (y > 1.570796327f)
    {
        y = 3.141592654f - y;
        sign = -1.0f;
    }
    else if (y < -1.570796327f)
    {
        y = -3.141592654f - y;
        sign = -1.0f;
    }
    else
    {
        sign = +1.0f;
    }

    float y2 = y * y;

    // 11-degree minimax approximation
    *pSin = ( ( ( ( (-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f ) * y2 + 0.0083333310f ) * y2 - 0.16666667f ) * y2 + 1.0f ) * y;

    // 10-degree minimax approximation
    float p = ( ( ( ( -2.6051615e-07f * y2 + 2.4760495e-05f ) * y2 - 0.0013888378f ) * y2 + 0.041666638f ) * y2 - 0.5f ) * y2 + 1.0f;
    *pCos = sign*p;
}

struct __declspec(align(16)) XMMATRIX;
typedef const XMMATRIX& CXMMATRIX;

struct __declspec(align(16)) XMMATRIX {
    XMVECTOR r[4];

    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M)
    {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
    XMMATRIX& operator*=(CXMMATRIX M);
    XMMATRIX operator*(CXMMATRIX M) const;
};

inline XMMATRIX XMMatrixMultiply(CXMMATRIX M1, CXMMATRIX M2)
{
    XMMATRIX mResult;
    XMVECTOR vW = M1.r[0];
    XMVECTOR vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    XMVECTOR vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[0] = vX;
    vW = M1.r[1];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[1] = vX;
    vW = M1.r[2];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[2] = vX;
    vW = M1.r[3];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[3] = vX;
    return mResult;
}

inline XMMATRIX& XMMATRIX::operator*=(CXMMATRIX M)
{
    *this = XMMatrixMultiply(*this, M);
    return *this;
}

inline XMMATRIX XMMATRIX::operator*(CXMMATRIX M) const
{
    return XMMatrixMultiply(*this, M);
}

inline XMMATRIX XMMatrixRotationX(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = g_XMIdentityR3;
    return M;
}

inline XMMATRIX XMMatrixRotationY(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = g_XMIdentityR3;
    return M;
}

inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}

}

// src: PC_PDB_2019 (NiMatrix3: three 16-byte rows)
struct NiMatrix3 {
    DirectX::XMVECTOR rows[3];

    explicit NiMatrix3(const DirectX::XMMATRIX& matrix)
    {
        rows[0] = matrix.r[0];
        rows[1] = matrix.r[1];
        rows[2] = matrix.r[2];
    }

    void FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle);
};

// src: PC_PDB_2019 0x141b91600
void NiMatrix3::FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle)
{
    DirectX::XMMATRIX aroundX = DirectX::XMMatrixRotationX(-fXAngle);
    DirectX::XMMATRIX aroundY = DirectX::XMMatrixRotationY(-fYAngle);
    DirectX::XMMATRIX aroundZ = DirectX::XMMatrixRotationZ(-fZAngle);
    aroundX *= aroundZ;
    aroundX = aroundX * aroundY;
    *this = NiMatrix3(aroundX);
}
}   // namespace ns_NiMatrix3_FromEulerAnglesYZX

// @f4 0x141b91df0  gamebryo/corelibs/nimain/NiMatrix3.cpp:222
namespace ns_NiMatrix3_TransposeTimes {
struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order>
static __m128 permute(PackedFloat4 v)
{
    return _mm_shuffle_ps(v, v, order);
}

struct PackedBasis {
    __m128 axis[3];
};

extern __declspec(align(16)) const float DirectX_Internal_PermuteHelper_228_0_1_0_1_Permute_selectMask[4];

static inline __m128 dotBasisXYZ(__m128 a, __m128 b)
{
    PackedFloat4 product = _mm_mul_ps(a, b);
    PackedFloat4 yz = permute<_MM_SHUFFLE(2, 1, 2, 1)>(product);
    PackedFloat4 sum = _mm_add_ss(product, yz);
    sum = _mm_add_ss(sum, permute<_MM_SHUFFLE(1, 1, 1, 1)>(yz));
    return sum;
}

static inline __m128 packBasisXYZ(__m128 x, __m128 y, __m128 z, __m128 xyz, __m128 alternating)
{
    const int laneOrder = _MM_SHUFFLE(3, 2, 1, 0);
    x = permute<laneOrder>(x);
    y = permute<laneOrder>(y);
    // Take X and Y from alternating lanes, then fill Z and clear W.
    __m128 xy = _mm_or_ps(_mm_andnot_ps(alternating, x), _mm_and_ps(y, alternating));
    return _mm_and_ps(_mm_shuffle_ps(xy, permute<0>(z), laneOrder), xyz);
}

// Project each axis of the right basis onto the three axes of the left basis.
PackedBasis* NiMatrix3_TransposeTimes(const PackedBasis* left, PackedBasis* result, const PackedBasis* mat)
{
    __m128 leftX = left->axis[0];
    __m128 leftY = left->axis[1];
    __m128 leftZ = left->axis[2];
    __m128 rightX = mat->axis[0];
    __m128 rightY = mat->axis[1];
    __m128 rightZ = mat->axis[2];

    __m128 vWOFF;
    vWOFF.m128_u64[0] = ~0ull;
    vWOFF.m128_u32[2] = ~0u;
    vWOFF.m128_u32[3] = 0;

    PackedBasis product;
    PackedFloat4 xX = permute<0>(dotBasisXYZ(rightX, leftX));
    PackedFloat4 xY = permute<0>(dotBasisXYZ(rightX, leftY));
    PackedFloat4 xZ = dotBasisXYZ(rightX, leftZ);

    PackedFloat4 yX = permute<0>(dotBasisXYZ(rightY, leftX));
    PackedFloat4 yY = permute<0>(dotBasisXYZ(rightY, leftY));
    PackedFloat4 yZ = dotBasisXYZ(rightY, leftZ);

    PackedFloat4 zX = permute<0>(dotBasisXYZ(rightZ, leftX));
    PackedFloat4 zY = permute<0>(dotBasisXYZ(rightZ, leftY));
    PackedFloat4 zZ = dotBasisXYZ(rightZ, leftZ);

    __m128 alternating = _mm_load_ps(DirectX_Internal_PermuteHelper_228_0_1_0_1_Permute_selectMask);
    product.axis[0] = packBasisXYZ(xX, xY, xZ, vWOFF, alternating);
    product.axis[1] = packBasisXYZ(yX, yY, yZ, vWOFF, alternating);
    product.axis[2] = packBasisXYZ(zX, zY, zZ, vWOFF, alternating);
    *result = product;
    return result;
}
}   // namespace ns_NiMatrix3_TransposeTimes

// @f4 0x141b92030  gamebryo/corelibs/nimain/NiMatrix3.cpp:345
namespace ns_NiMatrix3_TransformVertices {
struct NiMatrix3 {
  __m128 rows[3];
};

void NiMatrix3_TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn,
                   unsigned uiVertexCount, const NiPoint3 *pInVertex, NiPoint3 *pOutVertex) {
  for (unsigned i = 0; i < uiVertexCount; ++i) {
    pOutVertex[i].x = trn.x + rot.rows[0].m128_f32[0] * pInVertex[i].x +
                  rot.rows[1].m128_f32[0] * pInVertex[i].y +
                  rot.rows[2].m128_f32[0] * pInVertex[i].z;
    pOutVertex[i].y = trn.y + rot.rows[0].m128_f32[1] * pInVertex[i].x +
                  rot.rows[1].m128_f32[1] * pInVertex[i].y +
                  rot.rows[2].m128_f32[1] * pInVertex[i].z;
    pOutVertex[i].z = trn.z + rot.rows[0].m128_f32[2] * pInVertex[i].x +
                  rot.rows[1].m128_f32[2] * pInVertex[i].y +
                  rot.rows[2].m128_f32[2] * pInVertex[i].z;
  }
}
}   // namespace ns_NiMatrix3_TransformVertices

// @f4 0x141b923e0  gamebryo/corelibs/nimain/NiMatrix3.cpp:367
namespace ns_NiMatrix3_TransformNormals_NiPoint3 {
inline __m128 XMLoadFloat3_(const float* p)
{
    __m128 x = _mm_load_ss(&p[0]);
    __m128 y = _mm_load_ss(&p[1]);
    __m128 z = _mm_load_ss(&p[2]);
    __m128 xy = _mm_unpacklo_ps(x, y);
    return _mm_movelh_ps(xy, z);
}

inline void XMStoreFloat3_(float* p, __m128 V)
{
    __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&p[0], V);
    _mm_store_ss(&p[1], T1);
    _mm_store_ss(&p[2], T2);
}

struct XMMATRIX_ { __m128 r[4]; };

inline __m128 XMVector3TransformNormal_(__m128 V, const XMMATRIX_& M)
{
    __m128 vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
    vResult = _mm_mul_ps(vResult, M.r[0]);
    __m128 vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    vTemp = _mm_mul_ps(vTemp, M.r[1]);
    vResult = _mm_add_ps(vResult, vTemp);
    vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    vTemp = _mm_mul_ps(vTemp, M.r[2]);
    vResult = _mm_add_ps(vResult, vTemp);
    return vResult;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    static void TransformNormals(const NiMatrix3& kMat, unsigned int uiVerts, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b923e0
void NiMatrix3::TransformNormals(const NiMatrix3& rot, unsigned int uiNormalCount, const NiPoint3* pInNormal, NiPoint3* pOutNormal)
{
    XMMATRIX_ M;
    M.r[0] = rot.m_pEntry[0].m_kVector;
    M.r[1] = rot.m_pEntry[1].m_kVector;
    M.r[2] = rot.m_pEntry[2].m_kVector;
    for (unsigned int i = 0; i < uiNormalCount; i++) {
        __m128 V = XMLoadFloat3_(&pInNormal[i].x);
        V = XMVector3TransformNormal_(V, M);
        XMStoreFloat3_(&pOutNormal[i].x, V);
    }
}
}   // namespace ns_NiMatrix3_TransformNormals_NiPoint3

// @f4 0x141b92470  gamebryo/corelibs/nimain/NiMatrix3.cpp:399
#pragma push_macro("F4_NI_MATRIX_NORMAL_TRANSFORMS")
#pragma push_macro("NDEBUG")
namespace ns_NiMatrix3_TransformNormals_NiPoint3A {
#define NDEBUG

#ifndef F4_NI_MATRIX_NORMAL_TRANSFORMS
#define F4_NI_MATRIX_NORMAL_TRANSFORMS

class NiPoint3A
{
public:
    __m128 vector;
};

class NiMatrix3
{
public:
    static void TransformNormals(const NiMatrix3&, unsigned int, const NiPoint3*, NiPoint3*);
    static void TransformNormals(const NiMatrix3&, unsigned int, const NiPoint3A*, NiPoint3A*);

private:
    __m128 rows[3];
};

#endif

// src: PC_PDB_2019 0x141b92470
void NiMatrix3::TransformNormals(const NiMatrix3& rot, unsigned int uiNormalCount,
                                 const NiPoint3A* pInNormal, NiPoint3A* pOutNormal)
{
    DirectX::XMMATRIX matrix;
    matrix.r[0] = rot.rows[0];
    matrix.r[1] = rot.rows[1];
    matrix.r[2] = rot.rows[2];
    for (unsigned int i = 0; i < uiNormalCount; ++i)
    {
        const __m128 normal = pInNormal->vector;
        const __m128 rotated = DirectX::XMVector3TransformNormal(normal, matrix);
        pOutNormal->vector = rotated;
        ++pOutNormal;
    }
}
}   // namespace ns_NiMatrix3_TransformNormals_NiPoint3A
#pragma pop_macro("F4_NI_MATRIX_NORMAL_TRANSFORMS")
#pragma pop_macro("NDEBUG")

// @f4 0x141b924c0  gamebryo/corelibs/nimain/NiMatrix3.cpp:432
namespace ns_NiMatrix3_TransformVerticesAndNormals {
inline __m128 XMLoadFloat3_(const float* p)
{
    __m128 x = _mm_load_ss(&p[0]);
    __m128 y = _mm_load_ss(&p[1]);
    __m128 z = _mm_load_ss(&p[2]);
    __m128 xy = _mm_unpacklo_ps(x, y);
    return _mm_movelh_ps(xy, z);
}

inline void XMStoreFloat3_(float* p, __m128 V)
{
    __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&p[0], V);
    _mm_store_ss(&p[1], T1);
    _mm_store_ss(&p[2], T2);
}

struct XMMATRIX_ { __m128 r[4]; };

inline __m128 XMVector3TransformNormal_(__m128 V, const XMMATRIX_& M)
{
    __m128 vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
    vResult = _mm_mul_ps(vResult, M.r[0]);
    __m128 vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    vTemp = _mm_mul_ps(vTemp, M.r[1]);
    vResult = _mm_add_ps(vResult, vTemp);
    vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    vTemp = _mm_mul_ps(vTemp, M.r[2]);
    vResult = _mm_add_ps(vResult, vTemp);
    return vResult;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    static void TransformVerticesAndNormals(const NiMatrix3& kMat, const NiPoint3& kTrans, unsigned int uiVerts, const NiPoint3* pkInVertex, NiPoint3* pkOutVertex, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b924c0
void NiMatrix3::TransformVerticesAndNormals(const NiMatrix3& rot, const NiPoint3& trn, unsigned int uiCount, const NiPoint3* pInVertex, NiPoint3* pOutVertex, const NiPoint3* pInNormal, NiPoint3* pOutNormal)
{
    XMMATRIX_ M;
    M.r[0] = rot.m_pEntry[0].m_kVector;
    M.r[1] = rot.m_pEntry[1].m_kVector;
    M.r[2] = rot.m_pEntry[2].m_kVector;
    __m128 T = XMLoadFloat3_(&trn.x);
    for (unsigned int i = 0; i < uiCount; i++) {
        __m128 V = XMLoadFloat3_(&pInVertex[i].x);
        V = _mm_add_ps(XMVector3TransformNormal_(V, M), T);
        XMStoreFloat3_(&pOutVertex[i].x, V);
        __m128 N = XMLoadFloat3_(&pInNormal[i].x);
        N = XMVector3TransformNormal_(N, M);
        XMStoreFloat3_(&pOutNormal[i].x, N);
    }
}
}   // namespace ns_NiMatrix3_TransformVerticesAndNormals

// @f4 0x141b92600  gamebryo/corelibs/nimain/NiMatrix3.cpp:489
// Rotates an array of 3-component vectors by the three rows of a matrix.
void NiMatrix3_TransformNormals(const float* rows, unsigned int count, const float* src, float* dst);

// 16-bit count variant; widens the count and forwards to the full version.
void NiMatrix3_TransformVectors(const float* rows, unsigned short count, const float* src, float* dst)
{
    NiMatrix3_TransformNormals(rows, count, src, dst);
}

// @f4 0x141b92610  gamebryo/corelibs/nimain/NiMatrix3.cpp:516
namespace ns_NiMatrix3_EigenSolveSymmetric {
// A row-major 3x4 transform matrix: src: layout inferred from the 48-byte copy in the disassembly.
__declspec(align(16)) struct Matrix3x4 {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
};

// A column-major 3x3 matrix.
struct Matrix3x3 {
    float m00, m10, m20;
    float m01, m11, m21;
    float m02, m12, m22;
};

// Scratch block used by the matrix helper.
struct MatrixScratch {
    uint64_t unk00;
};

bool NiMatrix3_Tridiagonal(Matrix3x4* matrix, void* arg, MatrixScratch* scratch);

void NiMatrix3_EigenSolveSymmetric(const Matrix3x4* src, void* afEigenvalue, Matrix3x3* akEigenvector)
{
    MatrixScratch scratch;
    Matrix3x4 kMat = *src;
    bool flip = NiMatrix3_Tridiagonal(&kMat, afEigenvalue, &scratch);

    akEigenvector->m00 = kMat.m00;
    akEigenvector->m10 = kMat.m10;
    akEigenvector->m20 = kMat.m20;
    akEigenvector->m01 = kMat.m01;
    akEigenvector->m11 = kMat.m11;
    akEigenvector->m21 = kMat.m21;
    if (flip) {
        akEigenvector->m02 = -kMat.m02;
        akEigenvector->m12 = -kMat.m12;
        akEigenvector->m22 = -kMat.m22;
    } else {
        akEigenvector->m02 = kMat.m02;
        akEigenvector->m12 = kMat.m12;
        akEigenvector->m22 = kMat.m22;
    }
}
}   // namespace ns_NiMatrix3_EigenSolveSymmetric

// @f4 0x141b926f0  gamebryo/corelibs/nimain/NiMatrix3.cpp:952
namespace ns_NiMatrix3_ToEulerAnglesZXY {
class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    bool IsOk() const;

    float x;
    float y;
    float z;
};

class NiPoint4
{
public:
    __m128 m_kVector;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const;

private:
    NiPoint4 m_pEntry[3];
};

float NiFastATan2(float y, float x);
extern const float NI_HALF_PI_NiMatrix3;

// src: PC_PDB_2019 0x141b926f0
bool NiMatrix3::ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const
{
    const float halfPi = NI_HALF_PI_NiMatrix3;
    const float sinX = m_pEntry[1].m_kVector.m128_f32[2];
    const float angle = sinX > -1.0f ? (!(sinX >= 1.0f) ? asinf(sinX) : halfPi) : -halfPi;
    rfXAngle = -angle;

    if (!(rfXAngle >= halfPi)) {
        if (rfXAngle > -halfPi) {
            rfZAngle = -NiFastATan2(-m_pEntry[1].m_kVector.m128_f32[0], m_pEntry[1].m_kVector.m128_f32[1]);
            rfYAngle = -NiFastATan2(-m_pEntry[0].m_kVector.m128_f32[2], m_pEntry[2].m_kVector.m128_f32[2]);
            NiPoint3(rfXAngle, rfYAngle, rfZAngle).IsOk();
            return true;
        }
        const float rotation = NiFastATan2(m_pEntry[2].m_kVector.m128_f32[0], m_pEntry[0].m_kVector.m128_f32[0]);
        rfYAngle = 0.0f;
        rfZAngle = rotation;
        NiPoint3(rfXAngle, rfYAngle, rfZAngle).IsOk();
        return false;
    } else {
        const float rotation = NiFastATan2(m_pEntry[2].m_kVector.m128_f32[0], m_pEntry[0].m_kVector.m128_f32[0]);
        rfYAngle = 0.0f;
        rfZAngle = -rotation;
        NiPoint3(rfXAngle, rfYAngle, rfZAngle).IsOk();
        return false;
    }
}
}   // namespace ns_NiMatrix3_ToEulerAnglesZXY

// @f4 0x141b92b00  gamebryo/corelibs/nimain/NiMatrix3.cpp:1129
namespace ns_NiMatrix3_LoadBinary {
// src: PC_PDB_2019 0x141b92b00

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    void ReadFloat(float& value)
    {
        absoluteCurrentPos += DoRead(&value, sizeof(value));
    }

    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char state[0x398];
    NiBinaryStream* m_pkIstr;
    unsigned char remaining[0x358];
};

class NiPoint4
{
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

class NiMatrix3
{
public:
    void LoadBinary(NiStream& stream);
    NiPoint4 m_pEntry[3];
};

static_assert(sizeof(NiMatrix3) == 48, "matrix layout");
static_assert(sizeof(NiStream) == 1784, "stream layout");

void NiMatrix3::LoadBinary(NiStream& stream)
{
    float p[9];
    for (unsigned int i = 0; i < 9; ++i)
        stream.m_pkIstr->ReadFloat(p[i]);

    m_pEntry[0].Set(p[0], p[3], p[6], 0.0f);
    m_pEntry[1].Set(p[1], p[4], p[7], 0.0f);
    m_pEntry[2].Set(p[2], p[5], p[8], 0.0f);
}
}   // namespace ns_NiMatrix3_LoadBinary

// @f4 0x141b92bf0  gamebryo/corelibs/nimain/NiMatrix3.cpp:1145
struct Cls {
    uint8_t unk00[0x3a0];
    void* unk3a0;
};

extern "C" void NiMatrix3_SaveBinary(float* data, Cls* self)
{
    for (int i = 0; i < 3; ++i) {
        float* row = data + i;
        for (int j = 0; j < 3; ++j) {
            void* obj = self->unk3a0;
            float value = *row;
            void** vtbl = *reinterpret_cast<void***>(obj);
            uint64_t r = reinterpret_cast<uint64_t(*)(void*, float*, int)>(vtbl[6])(obj, &value, 4);
            row += 4;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += r;
        }
    }
}

// @f4 0x141b92c90  gamebryo/corelibs/nimain/NiMatrix3.cpp:1156
// NiPoint4 and NiMatrix3 (Gamebryo/CoreLibs/NiMain): PC_PDB_2019 layouts. NiMatrix3 is 48 bytes: three rows of four
// floats (the fourth row of the 4x4 used below is the identity). Neither is a shared header yet.
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    float Determinant();

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b92c90
float NiMatrix3::Determinant()
{
    using namespace DirectX;
    return XMVectorGetX(XMMatrixDeterminant(
        XMMATRIX(_mm_load_ps(&m_pEntry[0].x), _mm_load_ps(&m_pEntry[1].x), _mm_load_ps(&m_pEntry[2].x), g_XMIdentityR3.v)));
}

// @f4 0x141b93590  gamebryo/corelibs/nimain/NiMatrix3.cpp:954
extern "C" void NiPoint3_IsOk(float* out);

struct NiMatrix3_lambda_a1d1594f_operator_call_Struct {
    float* unk00;
    float* unk08;
    float* unk10;
};

extern "C" void NiMatrix3_lambda_a1d1594f_operator_call(NiMatrix3_lambda_a1d1594f_operator_call_Struct* self)
{
    float z = *self->unk10;
    float y = *self->unk08;
    float x = *self->unk00;
    float out[3];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    NiPoint3_IsOk(out);
}
