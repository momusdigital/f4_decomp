// Functions of Umbra/ReceiverMaskCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <immintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x1428a84c0
namespace ns_Umbra_ReceiverMaskCuller_ctor {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

struct ReceiverMaskData
{
    ReceiverMaskData()
    {
        memset(m_mask, 0, sizeof(m_mask));
        m_bounds[0] = _mm_set1_ps(64.0f);
        m_bounds[1] = _mm_set1_ps(128.0f);
        m_bounds[2] = _mm_set1_ps(65534.0f);
    }

    __m128 m_bounds[3];
    unsigned short m_mask[0x4000];
};

class ReceiverMaskCuller
{
 public:
    ReceiverMaskCuller();

 private:
    Matrix4x4 m_worldToLight;
    Matrix4x4 m_lightToWorld;
    Matrix4x4 m_worldToMask;
    ReceiverMaskData m_data;
};

// src: PDB 1.10.155 0x1428a84c0 (Umbra::ReceiverMaskCuller::ReceiverMaskCuller)
ReceiverMaskCuller::ReceiverMaskCuller()
{
}
}
}   // namespace ns_Umbra_ReceiverMaskCuller_ctor

// @f4 0x1428a9360
namespace ns_Umbra_ReceiverMaskCuller_operator_assign {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

struct ReceiverMaskData
{
    __m128 m_bounds[3];
    unsigned short m_mask[0x4000];
};

class ReceiverMaskCuller
{
 public:
    ReceiverMaskCuller& operator=(const ReceiverMaskCuller& other);

 private:
    Matrix4x4 m_worldToLight;
    Matrix4x4 m_lightToWorld;
    Matrix4x4 m_worldToMask;
    ReceiverMaskData m_data;
};

// src: PDB 1.10.155 0x1428a9360 (Umbra::ReceiverMaskCuller::operator=)
ReceiverMaskCuller& ReceiverMaskCuller::operator=(const ReceiverMaskCuller& other)
{
    m_worldToLight = other.m_worldToLight;
    m_lightToWorld = other.m_lightToWorld;
    m_worldToMask = other.m_worldToMask;
    m_data = other.m_data;
    return *this;
}
}
}   // namespace ns_Umbra_ReceiverMaskCuller_operator_assign

// @f4 0x1428aa260
namespace ns_Umbra_ReceiverMaskCuller_addAABB {
namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class ReceiverMask
{
 public:
    void addAABB(const Vector3& mn, const Vector3& mx);
};

class ReceiverMaskCuller
{
 public:
    void addAABB(const Vector3& mn, const Vector3& mx);
    void computeLightSpaceAABB(Vector3& outMin, Vector3& outMax, const Vector3& mn, const Vector3& mx) const;

 private:
    unsigned char m_header[0xc0];
    ReceiverMask m_mask;
};

// src: PDB 1.10.155 0x1428aa260 (Umbra::ReceiverMaskCuller::addAABB)
void ReceiverMaskCuller::addAABB(const Vector3& mn, const Vector3& mx)
{
    Vector3 lsMin;
    Vector3 lsMax;
    computeLightSpaceAABB(lsMin, lsMax, mn, mx);
    m_mask.addAABB(lsMin, lsMax);
}
}
}   // namespace ns_Umbra_ReceiverMaskCuller_addAABB

// @f4 0x1428ac110
namespace ns_Umbra_ReceiverMaskCuller_computeLightSpaceAABB {
// Umbra occlusion library math (licensed engine middleware, not public code).
namespace Umbra
{
    // Row-major 4x4 matrix; rows 0-2 hold the rotation and the translation in column 3.
    class Matrix4x4
    {
    public:
        float m[4][4];
    };

    class Vector3
    {
    public:
        Vector3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
        float& operator[](int i) { return (&x)[i]; }
        const float& operator[](int i) const { return (&x)[i]; }

        float x;
        float y;
        float z;
    };

    template <class T> inline const T& min(const T& a, const T& b) { return (a <= b) ? a : b; }
    template <class T> inline const T& max(const T& a, const T& b) { return (a >= b) ? a : b; }
}

// Reasoned: transforms the box (kMin, kMax) by kMatrix and returns the bounds of the result
// (each output axis adds the smaller or larger product per input axis, plus the translation).
void Umbra_ReceiverMaskCuller_computeLightSpaceAABB(const Umbra::Matrix4x4& kMatrix, Umbra::Vector3& kOutMin, Umbra::Vector3& kOutMax, const Umbra::Vector3& kMin, const Umbra::Vector3& kMax)
{
    kOutMin = kOutMax = Umbra::Vector3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 3; ++i)
    {
        float fX = kMatrix.m[i][0];
        float fY = kMatrix.m[i][1];
        float fZ = kMatrix.m[i][2];
        float fT = kMatrix.m[i][3];
        kOutMin[i] += Umbra::min(fX * kMin[0], fX * kMax[0]);
        kOutMin[i] += Umbra::min(fY * kMin[1], fY * kMax[1]);
        kOutMin[i] += Umbra::min(fZ * kMin[2], fZ * kMax[2]);
        kOutMin[i] += fT;
        kOutMax[i] += Umbra::max(fX * kMin[0], fX * kMax[0]);
        kOutMax[i] += Umbra::max(fY * kMin[1], fY * kMax[1]);
        kOutMax[i] += Umbra::max(fZ * kMin[2], fZ * kMax[2]);
        kOutMax[i] += fT;
    }
}
}   // namespace ns_Umbra_ReceiverMaskCuller_computeLightSpaceAABB

// @f4 0x1428ac2e0
namespace ns_Umbra_ReceiverMaskCuller_computeLightSpaceAABB_SIMD {
// Private stand-in until include/ has the type; touched __m128 fields are named by their offsets.
namespace Umbra
{
    class ReceiverMaskCuller
    {
    public:
        // src: PDB 1.10.155 (function name)
        void computeLightSpaceAABB_SIMD(__m128& outMin, __m128& outMax, const __m128& first, const __m128& second) const;

    private:
        uint8_t unknown000[0x40];
        __m128 unknown040;
        __m128 unknown050;
        __m128 unknown060;
        __m128 unknown070;
    };

    // src: PDB 1.10.155 0x1428ac2e0 (function name)
    void ReceiverMaskCuller::computeLightSpaceAABB_SIMD(__m128& outMin, __m128& outMax, const __m128& first, const __m128& second) const
    {
        __m128 translation = unknown070; // Q14: copy of the translation row, kept for the bytes (the PDB lists no such local); reading the row directly at both adds is 317 B against 338 B

        __m128 firstX = _mm_mul_ps(_mm_shuffle_ps(first, first, 0), unknown040);
        __m128 firstY = _mm_mul_ps(_mm_shuffle_ps(first, first, 0x55), unknown050);
        __m128 firstZ = _mm_mul_ps(_mm_shuffle_ps(first, first, 0xaa), unknown060);
        __m128 secondX = _mm_mul_ps(_mm_shuffle_ps(second, second, 0), unknown040);
        __m128 secondY = _mm_mul_ps(_mm_shuffle_ps(second, second, 0x55), unknown050);
        __m128 secondZ = _mm_mul_ps(_mm_shuffle_ps(second, second, 0xaa), unknown060);

        __m128 maskX = _mm_cmplt_ps(secondX, firstX);
        __m128 maskY = _mm_cmplt_ps(secondY, firstY);
        __m128 maskZ = _mm_cmplt_ps(secondZ, firstZ);

        __m128 minX = _mm_or_ps(_mm_and_ps(maskX, secondX), _mm_andnot_ps(maskX, firstX));
        __m128 minY = _mm_or_ps(_mm_and_ps(maskY, secondY), _mm_andnot_ps(maskY, firstY));
        __m128 minZ = _mm_or_ps(_mm_and_ps(maskZ, secondZ), _mm_andnot_ps(maskZ, firstZ));

        __m128 maxX = _mm_or_ps(_mm_and_ps(maskX, firstX), _mm_andnot_ps(maskX, secondX));
        __m128 maxY = _mm_or_ps(_mm_and_ps(maskY, firstY), _mm_andnot_ps(maskY, secondY));
        __m128 maxZ = _mm_or_ps(_mm_and_ps(maskZ, firstZ), _mm_andnot_ps(maskZ, secondZ));

        outMin = _mm_add_ps(_mm_add_ps(_mm_add_ps(minX, translation), minY), minZ);
        outMax = _mm_add_ps(_mm_add_ps(_mm_add_ps(maxX, translation), maxY), maxZ);
    }
}
}   // namespace ns_Umbra_ReceiverMaskCuller_computeLightSpaceAABB_SIMD

// @f4 0x1428af060
void* Umbra_ReceiverMaskCuller_getWorldToLightClip(void* self) {
    return self;
}

// @f4 0x1428b2480
struct ScreenDepth {
  __m128 view[4];
  __m128 columns[4];
  __m128 viewParameters[4];
  __m128 screenScale, screenLimit, depthScale;
  unsigned short depths[128][128];
};

static inline __m128 selectLanes(__m128 mask, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(mask, yes), _mm_andnot_ps(mask, no));
}

bool Umbra_ReceiverMaskCuller_isAABBVisible_SIMD(const ScreenDepth &buffer, const __m128 &low,
                   const __m128 &high) {
  const __m128 columnX = buffer.columns[0];
  const __m128 columnY = buffer.columns[1];
  const __m128 columnZ = buffer.columns[2];
  const __m128 columnW = buffer.columns[3];
  const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
  const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
  const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
  const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
  const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
  const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
  __m128 lx = _mm_mul_ps(lxLane, columnX);
  __m128 ly = _mm_mul_ps(lyLane, columnY);
  __m128 lz = _mm_mul_ps(lzLane, columnZ);
  __m128 hx = _mm_mul_ps(hxLane, columnX);
  __m128 hy = _mm_mul_ps(hyLane, columnY);
  __m128 hz = _mm_mul_ps(hzLane, columnZ);
  __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
         mz = _mm_cmplt_ps(hz, lz);
  __m128 minimum =
      _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, hx, lx)),
                            selectLanes(my, hy, ly)),
                 selectLanes(mz, hz, lz));
  __m128 maximum =
      _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, lx, hx)),
                            selectLanes(my, ly, hy)),
                 selectLanes(mz, lz, hz));

  __m128i bounds, depth;
  _mm_store_si128(&bounds, _mm_setzero_si128());
  depth.m128i_i32[0] = 0;

  // Round the upper bounds outward for the half-open scan.
  __m128 rect = _mm_movelh_ps(minimum, maximum);
  rect = _mm_add_ps(
      _mm_mul_ps(rect, buffer.screenScale),
      _mm_add_ps(buffer.screenScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
  rect = _mm_min_ps(buffer.screenLimit, _mm_max_ps(_mm_setzero_ps(), rect));
  __m128 z =
      _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), buffer.depthScale);
  z = _mm_min_ps(buffer.depthScale, _mm_max_ps(_mm_setzero_ps(), z));
  _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
  _mm_store_si128(&depth, _mm_cvttps_epi32(z));

  for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
    for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
      if (depth.m128i_i32[0] < buffer.depths[y][x])
        return true;
  return false;
}
