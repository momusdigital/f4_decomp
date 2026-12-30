// Functions of Umbra/ReceiverMaskCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>

// @f4 0x1428af4c0
void UmbraMatrix4x4Transpose(float (*matrix)[4]);

namespace Umbra
{

template <class T>
inline const T& min(const T& a, const T& b)
{
    return b <= a ? b : a;
}

template <class T>
inline const T& max(const T& a, const T& b)
{
    return a <= b ? b : a;
}

class Vector3
{
public:
    Vector3()
    {
    }

    Vector3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue)
    {
    }

    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z)
    {
    }

    Vector3 operator+(const Vector3& other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const
    {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator*(float scale) const
    {
        return Vector3(x * scale, y * scale, z * scale);
    }

    Vector3& operator+=(const Vector3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    Vector3& operator-=(const Vector3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

inline Vector3 min(const Vector3& a, const Vector3& b)
{
    return Vector3(min(a.x, b.x), min(a.y, b.y), min(a.z, b.z));
}

inline Vector3 max(const Vector3& a, const Vector3& b)
{
    return Vector3(max(a.x, b.x), max(a.y, b.y), max(a.z, b.z));
}

class Matrix4x4
{
public:
    Vector3 transformDivByW(const Vector3& v) const
    {
        double w = 1.0 / (double)(v.x * m[3][0] + v.y * m[3][1] + v.z * m[3][2] + m[3][3]);
        return Vector3((float)((v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2] + m[0][3]) * w),
                       (float)((v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2] + m[1][3]) * w),
                       (float)((v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2] + m[2][3]) * w));
    }

    Vector3 transform(const Vector3& v) const
    {
        return Vector3(v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2] + m[0][3],
                       v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2] + m[1][3],
                       v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2] + m[2][3]);
    }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        float* dst = &m[0][0];
        const float* src = &other.m[0][0];
        for (int i = 0; i < 16; i++)
            dst[i] = src[i];
        return *this;
    }

    float m[4][4];
};

class ImpOcclusionBuffer
{
public:
    uint8_t pad00[0x590];
    const float* depthData;
};

class DownsampledDepthBuffer
{
public:
    float depth[16 * 16];
};

class ReceiverMask
{
public:
    // src: PDB 1.10.155
    bool addAABB(const Vector3& mn, const Vector3& mx);

    uint64_t unk00;
};

class ReceiverMaskCuller
{
public:
    // src: PDB 1.10.155
    void init(const Vector3& viewVector, const Matrix4x4& depthMatrix, const Matrix4x4& transformMatrix,
              const Matrix4x4& worldToReceiver, const ImpOcclusionBuffer* occlusionBuffer, float maxDepth);

    Matrix4x4 m_worldToReceiver;
    Matrix4x4 m_receiverToWorld;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ReceiverMask m_mask;
};

} // namespace Umbra

Umbra::DownsampledDepthBuffer* Umbra_DownsampledDepthBuffer_ctor(Umbra::DownsampledDepthBuffer* buffer, const Umbra::Matrix4x4*,
                                             const Umbra::Matrix4x4*, const Umbra::Vector3*,
                                             const Umbra::ImpOcclusionBuffer* occlusionBuffer)
{
    const float* src = occlusionBuffer->depthData;
    for (int y = 0; y < 64; y += 4)
    {
        for (int x = 0; x < 64; x += 4)
        {
            float maxVal = 0.0f;
            for (int dy = 0; dy < 4; dy++)
            {
                for (int dx = 0; dx < 4; dx++)
                {
                    int px = x + dx;
                    int py = y + dy;
                    float v = src[((((py >> 2) << 4) + (px >> 2)) * 4 + (py & 3)) * 4 + (px & 3)];
                    if (v != 1.0f && v > maxVal)
                        maxVal = v;
                }
            }
            buffer->depth[(y >> 2) * 16 + (x >> 2)] = maxVal;
        }
    }
    return buffer;
}

namespace Umbra
{

// src: PDB 1.10.155 0x1428af4c0
void ReceiverMaskCuller::init(const Vector3& viewVector, const Matrix4x4& depthMatrix,
                              const Matrix4x4& transformMatrix, const Matrix4x4& worldToReceiver,
                              const ImpOcclusionBuffer* occlusionBuffer, float maxDepth)
{
    DownsampledDepthBuffer depthBuffer;
    Umbra_DownsampledDepthBuffer_ctor(&depthBuffer, &depthMatrix, &transformMatrix, &viewVector, occlusionBuffer);

    m_worldToReceiver = worldToReceiver;
    m_receiverToWorld = worldToReceiver;
    UmbraMatrix4x4Transpose(m_receiverToWorld.m);

    const float half = 0.0625f;
    Vector3 corner = transformMatrix.transformDivByW(Vector3(-1.0f, -1.0f, 0.0f));
    Vector3 dx = transformMatrix.transformDivByW(Vector3(1.0f, -1.0f, 0.0f)) - corner;
    Vector3 dy = transformMatrix.transformDivByW(Vector3(-1.0f, 1.0f, 0.0f)) - corner;
    Vector3 stepX = dx * half;
    Vector3 stepY = dy * half;

    const float* depth = depthBuffer.depth;
    Vector3 rowStart = corner;
    for (int y = 0; y < 16; y++)
    {
        Vector3 pos = rowStart;
        rowStart += stepY;
        float fy = (float)y * 0.125f + half - 1.0f;

        for (int x = 0; x < 16; x++, depth++)
        {
            float fx = (float)x * 0.125f + half - 1.0f;
            float d = *depth;
            float z = min(d, maxDepth);

            if (z == 0.0f)
            {
                pos += stepX;
                continue;
            }

            Vector3 nearPts[4] = { pos, pos + stepY, pos + stepX + stepY, pos + stepX };
            Vector3 farDelta[4] = {
                transformMatrix.transformDivByW(Vector3(fx - half, fy - half, z)),
                transformMatrix.transformDivByW(Vector3(fx - half, fy + half, z)),
                transformMatrix.transformDivByW(Vector3(fx + half, fy + half, z)),
                transformMatrix.transformDivByW(Vector3(fx + half, fy - half, z))
            };
            farDelta[0] -= nearPts[0];
            farDelta[1] -= nearPts[1];
            farDelta[2] -= nearPts[2];
            farDelta[3] -= nearPts[3];

            for (int slice = 0; slice < 4; slice++)
            {
                Vector3 mn(FLT_MAX, FLT_MAX, FLT_MAX);
                Vector3 mx(-FLT_MAX, -FLT_MAX, -FLT_MAX);
                float t0 = (float)slice * 0.25f;
                float t1 = ((float)slice + 1.0f) * 0.25f;

                Vector3 p;
                for (int i = 0; i < 4; i++)
                {
                    const Vector3& np = nearPts[i];
                    const Vector3& fd = farDelta[i];
                    p = worldToReceiver.transform(np + fd * t0);
                    mn = min(mn, p);
                    mx = max(mx, p);

                    p = worldToReceiver.transform(np + fd * t1);
                    mn = min(mn, p);
                    mx = max(mx, p);
                }

                m_mask.addAABB(mn, mx);
            }

            pos += stepX;
        }
    }
}

} // namespace Umbra
