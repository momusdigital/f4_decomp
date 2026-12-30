// Functions of gamebryo/corelibs/nimain/win32/NiPoint3_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc5530  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:23
extern void* NiPoint3_ms_pSqrtTable;
void* NiPoint3_InitSqrtTable();

void NiPoint3_SDMInit()
{
    NiPoint3_ms_pSqrtTable = NiPoint3_InitSqrtTable();
}

// @f4 0x141bc5550  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:28
extern void* NiPoint3_ms_pSqrtTable;
void NiFree_NiMemoryDefines(void*);

void NiPoint3_SDMShutdown()
{
    NiFree_NiMemoryDefines(NiPoint3_ms_pSqrtTable);
    NiPoint3_ms_pSqrtTable = 0;
}

// @f4 0x141bc5580  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:44
namespace ns_NiPoint3_UnitizeVectors {
extern const unsigned* NiPoint3_ms_pSqrtTable;

struct MeshNormal
{
    float x, y, z;

    float InverseLength() const
    {
        union FloatBits { float value; unsigned bits; } length;
        length.value = x * x + y * y + z * z;
        if (length.bits == 0)
            return 0.0f;

        short exponent = static_cast<short>((length.bits >> 23) - 127);
        unsigned mantissa = length.bits & 0x7fffff;
        if (exponent & 1)
            mantissa |= 0x800000;
        unsigned index = mantissa >> 16;
        int half = exponent >> 1;
        unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
        length.bits = NiPoint3_ms_pSqrtTable[index] | rootExponent;
        return 1.0f / length.value;
    }

    void Normalize()
    {
        float scale = InverseLength();
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

// src: triangle geometry callers and the shared square-root table
void NormalizeMeshNormals(MeshNormal* pkV, unsigned count, unsigned uiStride)
{
    for (unsigned i = 0; i < count; ++i) {
        pkV->Normalize();
        pkV = reinterpret_cast<MeshNormal*>(reinterpret_cast<char*>(pkV) + uiStride);
    }
}
}   // namespace ns_NiPoint3_UnitizeVectors

// @f4 0x141bc5950  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:98
namespace ns_NiPoint3_PointsEqualFloatTimesPoints {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    static void PointsEqualFloatTimesPoints(NiPoint3* __restrict result, float scale,
                                            const NiPoint3* __restrict points, unsigned int count);
};

inline NiPoint3 operator*(float scale, const NiPoint3& point)
{
    return point * scale;
}

// src: reasoned name (scales each point in the input array)
void NiPoint3::PointsEqualFloatTimesPoints(NiPoint3* __restrict pkDst, float f,
                                           const NiPoint3* __restrict pkSrc, unsigned int uiVerts)
{
    for (unsigned int i = 0; i < uiVerts; ++i) {
        pkDst[i] = f * pkSrc[i];
    }
}
}   // namespace ns_NiPoint3_PointsEqualFloatTimesPoints

// @f4 0x141bc5ab0  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:107
class NiPoint3
{
public:
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    static void PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts);
};

inline NiPoint3 operator*(float fScalar, const NiPoint3& pt)
{
    return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
}

// src: PC_PDB_2019 0x141bc5ab0
void NiPoint3::PointsPlusEqualFloatTimesPoints(NiPoint3* pkDst, float f, const NiPoint3* pkSrc, unsigned int uiVerts)
{
    for (unsigned int i = 0; i < uiVerts; i++)
    {
        pkDst[i] += f * pkSrc[i];
    }
}

// @f4 0x141bc5c60  gamebryo/corelibs/nimain/win32/NiPoint3_Win32.cpp:115
struct BlendPoint {
    float x, y, z;

    BlendPoint(float a, float b, float c) : x(a), y(b), z(c) {}

    BlendPoint& operator=(const BlendPoint& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    BlendPoint operator*(float scale) const
    {
        return BlendPoint(x * scale, y * scale, z * scale);
    }

    BlendPoint operator+(const BlendPoint& rhs) const
    {
        return BlendPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

void NiPoint3_WeightedPointsPlusWeightedPoints(BlendPoint* points, float weight, const BlendPoint* target, unsigned count)
{
    const float other = 1.0f - weight;
    for (unsigned i = 0; i < count; ++i) {
        points[i] = target[i] * other + points[i] * weight;
    }
}
