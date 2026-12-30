// Functions of gamebryo/corelibs/nicollision/NiTriIntersect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include <windows.h>
#include "shared/Vector3.h"
#include "types/NiTriIntersect.h"

// @f4 0x141bf3d70  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:29
namespace ns_NiTriIntersect_ctor {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& from) { x = from.x; y = from.y; z = from.z; return *this; }
    NiPoint3 Difference(const NiPoint3& origin) const {
        NiPoint3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

extern const NiPoint3 NiPoint3_ZERO;
struct TriangleMotion {
    const NiPoint3* vertices[3];
    const NiPoint3* velocity;
};
struct TriangleAxes {
    NiPoint3 directions[6];
    float projections[7][3];
};
struct NiTriIntersect {
    TriangleMotion first, second;
    NiPoint3 relativeOrigin, relativeVelocity, contactNormal;
    float m_fNxMdNxM;
    NiPoint3 separatingAxes[4];
    float projections[6][3];
    TriangleAxes firstAxes, secondAxes;
    int m_uiAxis;
    float firstProjection[3], secondProjection[3];
    unsigned firstOrder[3], secondOrder[3];
    float maxTime, firstContactTime;
    NiPoint3 m_kIntrPt;
};

template<class T, size_t N>
inline void ClearTriangle(T (&field)[N]) {
    std::fill_n(reinterpret_cast<unsigned char*>(field), sizeof(field), static_cast<unsigned char>(0));
}
NiTriIntersect* NiTriIntersect_ctor(NiTriIntersect* intersection, const NiPoint3* const* apkP,
    const NiPoint3& rkV0, const NiPoint3* const* apkQ, const NiPoint3& rkV1)
{
    intersection->first.velocity = &rkV0;
    intersection->second.velocity = &rkV1;
    memcpy_s(intersection->first.vertices, sizeof(intersection->first.vertices), apkP, sizeof(intersection->first.vertices));
    memcpy_s(intersection->second.vertices, sizeof(intersection->second.vertices), apkQ, sizeof(intersection->second.vertices));
    intersection->relativeVelocity = rkV1.Difference(rkV0);
    intersection->firstAxes.directions[0] = intersection->first.vertices[1]->Difference(*intersection->first.vertices[0]);
    intersection->firstAxes.directions[1] = intersection->first.vertices[2]->Difference(*intersection->first.vertices[0]);
    intersection->secondAxes.directions[0] = intersection->second.vertices[1]->Difference(*intersection->second.vertices[0]);
    intersection->secondAxes.directions[1] = intersection->second.vertices[2]->Difference(*intersection->second.vertices[0]);
    intersection->relativeOrigin = intersection->second.vertices[0]->Difference(*intersection->first.vertices[0]);
    intersection->m_uiAxis = 0;
    intersection->contactNormal = NiPoint3_ZERO;
    intersection->m_fNxMdNxM = 0.0f;
    intersection->separatingAxes[3] = NiPoint3_ZERO;
    intersection->separatingAxes[0] = intersection->separatingAxes[1] = intersection->separatingAxes[2] = intersection->separatingAxes[3];
    intersection->projections[0][0] = intersection->projections[0][1] = intersection->projections[0][2] = 0.0f;
    intersection->projections[1][0] = intersection->projections[1][1] = intersection->projections[1][2] = 0.0f;
    intersection->projections[2][0] = intersection->projections[2][1] = intersection->projections[2][2] = 0.0f;
    intersection->projections[3][0] = intersection->projections[3][1] = intersection->projections[3][2] = 0.0f;
    intersection->projections[4][0] = intersection->projections[4][1] = intersection->projections[4][2] = 0.0f;
    intersection->projections[5][0] = intersection->projections[5][1] = intersection->projections[5][2] = 0.0f;
    intersection->firstAxes.directions[5] = NiPoint3_ZERO;
    intersection->firstAxes.directions[0] = intersection->firstAxes.directions[1] = intersection->firstAxes.directions[2] = intersection->firstAxes.directions[3] = intersection->firstAxes.directions[4] = intersection->firstAxes.directions[5];
    intersection->firstAxes.projections[0][0] = intersection->firstAxes.projections[0][1] = intersection->firstAxes.projections[0][2] =
        intersection->firstAxes.projections[1][0] = intersection->firstAxes.projections[1][1] = intersection->firstAxes.projections[1][2] = 0.0f;
    intersection->firstAxes.projections[2][0] = intersection->firstAxes.projections[2][1] = intersection->firstAxes.projections[2][2] = 0.0f;
    intersection->firstAxes.projections[3][0] = intersection->firstAxes.projections[3][1] = intersection->firstAxes.projections[3][2] = 0.0f;
    intersection->firstAxes.projections[4][0] = intersection->firstAxes.projections[4][1] = intersection->firstAxes.projections[4][2] = 0.0f;
    intersection->firstAxes.projections[5][0] = intersection->firstAxes.projections[5][1] = intersection->firstAxes.projections[5][2] = 0.0f;
    intersection->firstAxes.projections[6][0] = intersection->firstAxes.projections[6][1] = intersection->firstAxes.projections[6][2] = 0.0f;
    intersection->secondAxes.directions[5] = NiPoint3_ZERO;
    intersection->secondAxes.directions[0] = intersection->secondAxes.directions[1] = intersection->secondAxes.directions[2] = intersection->secondAxes.directions[3] = intersection->secondAxes.directions[4] = intersection->secondAxes.directions[5];
    intersection->secondAxes.projections[0][0] = intersection->secondAxes.projections[0][1] = intersection->secondAxes.projections[0][2] =
        intersection->secondAxes.projections[1][0] = intersection->secondAxes.projections[1][1] = intersection->secondAxes.projections[1][2] = 0.0f;
    intersection->secondAxes.projections[2][0] = intersection->secondAxes.projections[2][1] = intersection->secondAxes.projections[2][2] = 0.0f;
    intersection->secondAxes.projections[3][0] = intersection->secondAxes.projections[3][1] = intersection->secondAxes.projections[3][2] = 0.0f;
    intersection->secondAxes.projections[4][0] = intersection->secondAxes.projections[4][1] = intersection->secondAxes.projections[4][2] = 0.0f;
    intersection->secondAxes.projections[5][0] = intersection->secondAxes.projections[5][1] = intersection->secondAxes.projections[5][2] = 0.0f;
    intersection->secondAxes.projections[6][0] = intersection->secondAxes.projections[6][1] = intersection->secondAxes.projections[6][2] = 0.0f;

    ClearTriangle(intersection->firstProjection);
    ClearTriangle(intersection->secondProjection);
    ClearTriangle(intersection->firstOrder);
    ClearTriangle(intersection->secondOrder);
    intersection->maxTime=0;
    intersection->firstContactTime=0;
    intersection->m_kIntrPt = NiPoint3_ZERO;
    return intersection;
}
}   // namespace ns_NiTriIntersect_ctor

// @f4 0x141bf4ac0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:349
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Tracker
{
    uint8_t  unk000[0x218];
    uint32_t unk218;
    uint8_t  unk21c[0xc];
    Vec3 unk228;
    Vec3 unk234;
    Vec3 unk240;
    float    unk24c;
    float    unk250;
};

bool NiTriIntersect_FindIntervals(Tracker* tracker, uint32_t id, Vec3* a, Vec3* b,
                   Vec3* c, Vec3* d, float deltaTime)
{
    float zA = a->z;
    float zC = c->x;

    if (zC > zA)
    {
        float reach = deltaTime * tracker->unk24c + zC;
        if (reach > zA)
            return false;

        float t = (zA - zC) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    float zC2 = c->z;
    float zA2 = a->x;
    if (zC2 >= zA2)
        return true;

    float reach = deltaTime * tracker->unk24c + zC2;
    if (reach >= zA2)
    {
        float t = (zA2 - zC2) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    return false;
}

// @f4 0x141bf4bf0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:396
namespace ns_NiTriIntersect_TestN {

struct NiTriIntersect {
    unsigned char boxState[64];
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    unsigned char triangleState[136];
    NiPoint3 edge0, edge1;
    NiPoint3 m_kN;
    unsigned char axisData[40];
    float projectedEdge0, projectedEdge1, projectedEdge2;
    float projectedBase, projectedVelocity;
    unsigned char intervalData[60];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[184];
    float m_fTime;
    bool TestN();
};

bool NiTriIntersect::TestN()
{
    NiPoint3 normal = edge0.Cross(edge1);
    m_kN = normal;
    projectedEdge0 = normal.Dot(otherEdge0);
    projectedEdge1 = m_kN.Dot(otherEdge1);
    projectedBase = m_kN.Dot(m_kD);
    projectedVelocity = m_kN.Dot(m_kW);

    float a = projectedBase;
    float b = a + projectedEdge0;
    float c = a + projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    if (low > 0.0f) {
        if (low + m_fTime * projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + m_fTime * projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestN

// @f4 0x141bf4e00  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:418
namespace ns_NiTriIntersect_TestM {

// NiTriIntersect, as TestM reads it: the relative motion, the first triangle's edges, the pair of edges whose
// cross product is the test axis, that axis, and the projections onto it.
struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 displacement, velocity;              // 0x40, 0x4c
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;                        // 0xe0, 0xec
    unsigned char secondTriangleState[0x84];
    NiPoint3 edgeA, edgeB;                        // 0x17c, 0x188
    NiPoint3 m_kM;                                // 0x194
    unsigned char axisState[0x28];
    float projectedEdge0, projectedEdge1;       // 0x1c8, 0x1cc
    float m_fMdE2;
    float m_fMdD;                        // 0x1d4
    float m_fMdW;                    // 0x1d8
    unsigned char intervalState[0x70];
    float m_fTime;                             // 0x24c
    bool TestM();
};

// src: PC_PDB_2019 0x141bf4e00 (NiTriIntersect::TestM; the TestMxF1 sibling 0x141bf5bc0 also subtracts an extent)
bool NiTriIntersect::TestM()
{
    NiPoint3 normal = edgeA.Cross(edgeB);
    m_kM = normal;
    projectedEdge0 = normal.Dot(edge0);
    projectedEdge1 = m_kM.Dot(edge1);
    m_fMdD = m_kM.Dot(displacement);
    m_fMdW = m_kM.Dot(velocity);

    float a = 0.0f;
    float b = projectedEdge0;
    float c = projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMdD;
    if (nearEnd > high) {
        if (nearEnd + m_fTime * m_fMdW > high)
            return false;
    } else if (!(m_fMdD >= low)) {
        if (!(m_fMdD + m_fTime * m_fMdW >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestM

// @f4 0x141bf5830  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:600
struct SweepTest
{
    uint8_t unk00[0x9c];
    float startX;
    uint8_t unkA0[0x8];
    float endX;
    uint8_t unkAC[0x8];
    float deltaX;
    uint8_t unkB8[0x8];
    float startY;
    uint8_t unkC4[0x8];
    float endY;
    uint8_t unkD0[0x8];
    float deltaY;
    uint8_t unkDC[0x54];
    float extent;
    uint8_t unk134[0x9c];
    float width;
    uint8_t unk1D4[0x78];
    float time;

    bool NiTriIntersect_TestE2xF1();
};

bool SweepTest::NiTriIntersect_TestE2xF1()
{
    deltaX = endX - startX;
    deltaY = endY - startY;
    float low;
    float high;
    if (extent >= 0.0f)
    {
        low = 0.0f;
        high = extent;
    }
    else
    {
        low = extent;
        high = 0.0f;
    }
    float first = deltaX;
    float second = deltaX - width;
    float nearest;
    float farthest;
    if (second >= first)
    {
        nearest = first;
        farthest = second;
    }
    else
    {
        nearest = second;
        farthest = first;
    }
    if (nearest > high)
    {
        if (deltaY * time + nearest > high)
            return false;
    }
    else if (!(farthest >= low))
    {
        if (!(deltaY * time + farthest >= low))
            return false;
    }
    return true;
}

// @f4 0x141bf5970  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:644
namespace ns_NiTriIntersect_TestMxF0 {

struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;
    unsigned char secondTriangleState[0x84];
    NiPoint3 otherEdge0, otherEdge1;
    NiPoint3 m_kM;
    NiPoint3 sideAxes[3];
    float m_fMdM;
    float axisProducts[5];
    float m_fMxF0dD;
    float otherBaseProjections[2];
    float m_fMxF0dW;
    float otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    float otherProjections[2];
    unsigned char intervalState[0x48];
    float m_fTime;
    bool TestMxF0();
};

bool NiTriIntersect::TestMxF0()
{
    m_fMdM = m_kM.Dot(m_kM);
    NiPoint3 normal = m_kM.Cross(otherEdge0);
    sideAxes[0] = normal;
    projectedEdge0 = normal.Dot(edge0);
    projectedEdge1 = sideAxes[0].Dot(edge1);
    m_fMxF0dD = sideAxes[0].Dot(displacement);
    m_fMxF0dW = sideAxes[0].Dot(velocity);

    float a = 0.0f;
    float b = projectedEdge0;
    float c = projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMxF0dD;
    float farEnd = nearEnd + m_fMdM;
    if (nearEnd > high) {
        if (nearEnd + m_fTime * m_fMxF0dW > high)
            return false;
    } else if (!(farEnd >= low)) {
        if (!(farEnd + m_fTime * m_fMxF0dW >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF0

// @f4 0x141bf5bc0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:668
namespace ns_NiTriIntersect_TestMxF1 {

struct NiTriIntersect {
    unsigned char initialState[0x40];
    NiPoint3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    NiPoint3 edge0, edge1;
    unsigned char secondTriangleState[0x90];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char otherEdgeState[0x0c];
    NiPoint3 m_kMxF1;
    unsigned char axisState[0x0c];
    float m_fMdM;
    unsigned char projectionState[0x18];
    float m_fMxF1dD;
    float otherBaseProjections[2];
    float m_fMxF1dW;
    float otherVelocityProjections[2];
    float triangleState[2];
    float projectedEdge0, projectedEdge1;
    unsigned char intervalState[0x44];
    float m_fTime;
    bool TestMxF1();
};

bool NiTriIntersect::TestMxF1()
{
    NiPoint3 normal = otherEdge1.Cross(otherEdge0);
    m_kMxF1 = normal;
    projectedEdge0 = normal.Dot(edge0);
    projectedEdge1 = m_kMxF1.Dot(edge1);
    m_fMxF1dD = m_kMxF1.Dot(displacement);
    m_fMxF1dW = m_kMxF1.Dot(velocity);

    float a = 0.0f;
    float b = projectedEdge0;
    float c = projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = m_fMxF1dD - m_fMdM;
    if (nearEnd > high) {
        if (nearEnd + m_fTime * m_fMxF1dW > high)
            return false;
    } else if (!(m_fMxF1dD >= low)) {
        if (!(m_fMxF1dD + m_fTime * m_fMxF1dW >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF1

// @f4 0x141bf5eb0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:713
namespace ns_NiTriIntersect_TestNxE0 {

struct NiTriIntersect {
    unsigned char boxState[0x40];
    NiPoint3 displacement, velocity;
    unsigned char triangleState[0x88];
    NiPoint3 edge0, edge1, normal, sideAxes[3];
    float m_fNdN;
    unsigned char axisProjections[0x14];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x1c];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float m_fTime;
    bool TestNxE0();
};

bool NiTriIntersect::TestNxE0()
{
    m_fNdN = this->normal.Dot(this->normal);
    NiPoint3 normal = this->normal.Cross(edge0);
    sideAxes[0] = normal;
    projectedEdge0 = normal.Dot(otherEdge0);
    projectedEdge1 = sideAxes[0].Dot(otherEdge1);
    projectedBase = sideAxes[0].Dot(displacement);
    projectedVelocity = sideAxes[0].Dot(velocity);

    float a = projectedBase;
    float b = a + projectedEdge0;
    float c = a + projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    if (low > m_fNdN) {
        if (low + m_fTime * projectedVelocity > m_fNdN)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + m_fTime * projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE0

// @f4 0x141bf6100  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:737
namespace ns_NiTriIntersect_TestNxE1 {

struct NiTriIntersect {
    unsigned char boxState[0x40];
    NiPoint3 displacement, velocity;
    unsigned char triangleState[0x88];
    NiPoint3 edge0, edge1, normal, sideAxes[3];
    float m_fNdN;
    unsigned char axisProjections[0x18];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float faceProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x10];
    NiPoint3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float m_fTime;
    bool TestNxE1();
};

bool NiTriIntersect::TestNxE1()
{
    NiPoint3 normal = this->normal.Cross(edge1);
    sideAxes[1] = normal;
    projectedEdge0 = normal.Dot(otherEdge0);
    projectedEdge1 = sideAxes[1].Dot(otherEdge1);
    projectedBase = sideAxes[1].Dot(displacement);
    projectedVelocity = sideAxes[1].Dot(velocity);

    float a = projectedBase;
    float b = a + projectedEdge0;
    float c = a + projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float lowerLimit = -m_fNdN;
    if (low > 0.0f) {
        if (low + m_fTime * projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= lowerLimit)) {
        if (!(high + m_fTime * projectedVelocity >= lowerLimit))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE1

// @f4 0x141bf6320  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:760

// src: PC_PDB_2019 0x141bf6320
bool NiTriIntersect::TestNxE2()
{
    float fW = m_fNxE1dW - m_fNxE0dW;
    float fF0 = m_fNxE1dF0 - m_fNxE0dF0;
    float fF1 = m_fNxE1dF1 - m_fNxE0dF1;
    m_fNxE2dF0 = fF0;
    m_fNxE2dF1 = fF1;
    m_fNxE2dD = m_fNxE1dD - m_fNxE0dD;
    float fD = m_fNxE2dD;
    float fB = fD + fF1;
    float fA = fD + fF0;
    m_fNxE2dW = fW;

    float fMin, fMax;
    if (fB >= fA) {
        if (fA >= fD) {
            fMin = fD;
            fMax = fB;
        } else {
            fMin = fA;
            fMax = (fB >= fD) ? fB : fD;
        }
    } else {
        if (fB >= fD) {
            fMin = fD;
            fMax = fA;
        } else {
            fMin = fB;
            fMax = (fA >= fD) ? fA : fD;
        }
    }

    float fNegNdN = -m_fNdN;
    if (fMin > 0.0f) {
        if (fMin + fW * m_fTime > 0.0f)
            return false;
    } else if (!(fMax >= fNegNdN)) {
        if (!(fMax + fW * m_fTime >= fNegNdN))
            return false;
    }
    return true;
}

// @f4 0x141bf6410  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:786
namespace ns_NiTriIntersect_FindN {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* firstVertices[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* secondVertices[3];
    const NiPoint3* m_rkV1;
    NiPoint3 displacement, relativeVelocity, motionAxis;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
    bool FindN();
};

bool NiTriIntersect::FindN() {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    firstNormal = firstEdge.cross(otherFirstEdge);
    firstFaceEdgeDelta = firstNormal.dot(secondEdge);
    firstFaceOtherEdgeDelta = firstNormal.dot(otherSecondEdge);
    afPSort[0] = 0;
    afPSort[1] = 0;
    afPSort[2] = 0;
    aiPIndex[0] = 0;
    aiPIndex[1] = 1;
    aiPIndex[2] = 2;
    firstFaceOrigin = firstNormal.dot(displacement);
    firstFaceSpeed = firstNormal.dot(relativeVelocity);
    const float a = firstFaceOrigin;
    const float b = a + firstFaceEdgeDelta;
    const float c = a + firstFaceOtherEdgeDelta;
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + duration * firstFaceSpeed > afPSort[2])
            return false;
        const float time = (-afQSort[0]) / firstFaceSpeed;
        if (time > contactTime) {
            contactTime = time;
            recordContact(1, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + duration * firstFaceSpeed >= afPSort[0]))
            return false;
        const float distance = -afQSort[2];
        const float time = distance / firstFaceSpeed;
        if (time > contactTime) {
            contactTime = time;
            recordContact(1, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindN

// @f4 0x141bf67a0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:810
namespace ns_NiTriIntersect_FindM {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, faceDelta, faceOtherDelta, facePlane, faceOrigin, faceSpeed;
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleFaceContact(TriangleSweep* sweep) {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    sweep->secondNormal = sweep->secondEdge.cross(sweep->otherSecondEdge);
    sweep->faceDelta = sweep->secondNormal.dot(sweep->firstEdge);
    sweep->faceOtherDelta = sweep->secondNormal.dot(sweep->otherFirstEdge);
    aiQIndex[0] = 0;
    aiQIndex[1] = 1;
    aiQIndex[2] = 2;
    sweep->faceOrigin = sweep->secondNormal.dot(sweep->displacement);
    sweep->faceSpeed = sweep->secondNormal.dot(sweep->relativeVelocity);
    afQSort[0] = sweep->faceOrigin;
    afQSort[1] = sweep->faceOrigin;
    afQSort[2] = sweep->faceOrigin;
    const float a = 0.0f;
    const float b = sweep->faceDelta;
    const float c = sweep->faceOtherDelta;
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->faceSpeed > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->faceSpeed >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindM

// @f4 0x141bf6b20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:834
namespace ns_NiTriIntersect_FindE0xF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edges of both triangles
bool TestFirstEdgePairContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[0] = sweep->firstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[0][0] = sweep->edgeAxes[0].dot(sweep->displacement);
    sweep->axisSpeeds[0][0] = sweep->edgeAxes[0].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceEdgeDelta, afPSort, aiPIndex);
    const float& origin = sweep->axisOrigins[0][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[0], afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[0][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[0][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF0

// @f4 0x141bf6e10  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:858
namespace ns_NiTriIntersect_FindE0xF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edge of one triangle and second edge of the other
bool TestFirstEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[1] = sweep->firstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[0][1] = sweep->edgeAxes[1].dot(sweep->displacement);
    sweep->axisSpeeds[0][1] = sweep->edgeAxes[1].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceOtherEdgeDelta, afPSort, aiPIndex);
    float origin = sweep->axisOrigins[0][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[0], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[0][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[0][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF1

// @f4 0x141bf7330  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:909
namespace ns_NiTriIntersect_FindE1xF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the second edge of one triangle and first edge of the other
bool TestSecondEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[2] = sweep->otherFirstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[1][0] = sweep->edgeAxes[2].dot(sweep->displacement);
    sweep->axisSpeeds[1][0] = sweep->edgeAxes[2].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            afPSort[0] = 0.0f;
            afPSort[1] = delta;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
            aiPIndex[2] = 2;
        } else {
            afPSort[0] = delta;
            afPSort[1] = 0.0f;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
            aiPIndex[2] = 2;
        }
    } else {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = delta;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }
    const float& origin = sweep->axisOrigins[1][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[1], afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[1][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[1][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF0

// @f4 0x141bf7650  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:934
namespace ns_NiTriIntersect_FindE1xF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the two second edges
bool TestSecondEdgePairContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->edgeAxes[3] = sweep->otherFirstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[1][1] = sweep->edgeAxes[3].dot(sweep->displacement);
    sweep->axisSpeeds[1][1] = sweep->edgeAxes[3].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceOtherEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            afPSort[0] = 0.0f;
            afPSort[1] = delta;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
            aiPIndex[2] = 2;
        } else {
            afPSort[0] = delta;
            afPSort[1] = 0.0f;
            afPSort[2] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
            aiPIndex[2] = 2;
        }
    } else {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = delta;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }
    float origin = sweep->axisOrigins[1][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[1], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[1][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[1][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF1

// @f4 0x141bf7ba0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:984
namespace ns_NiTriIntersect_FindE2xF0 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceFirstEdge, secondFaceOtherEdge, secondFaceThirdEdge, secondFaceOrigin, secondFaceSpeed;
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the first edge of the second triangle
bool TestThirdEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->axisOrigins[2][0] = sweep->axisOrigins[1][0] - sweep->axisOrigins[0][0];
    sweep->axisSpeeds[2][0] = sweep->axisSpeeds[1][0] - sweep->axisSpeeds[0][0];
    sweep->secondFaceThirdEdge = sweep->secondFaceOtherEdge - sweep->secondFaceFirstEdge;
    const float origin = sweep->axisOrigins[2][0];
    sortProjections(0.0f, sweep->firstFaceEdgeDelta, sweep->firstFaceEdgeDelta, afPSort, aiPIndex);
    sortProjections(origin, origin, sweep->secondFaceThirdEdge + origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[2][0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[2][0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF0

// @f4 0x141bf7e20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1009
namespace ns_NiTriIntersect_FindE2xF1 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the second edge of the second triangle
bool TestThirdEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->axisOrigins[2][1] = sweep->axisOrigins[1][1] - sweep->axisOrigins[0][1];
    sweep->axisSpeeds[2][1] = sweep->axisSpeeds[1][1] - sweep->axisSpeeds[0][1];
    sortProjections(0.0f, sweep->firstFaceOtherEdgeDelta, sweep->firstFaceOtherEdgeDelta, afPSort, aiPIndex);
    float origin = sweep->axisOrigins[2][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[2], origin, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->axisSpeeds[2][1] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->axisSpeeds[2][1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF1

// @f4 0x141bf80c0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1033
namespace ns_NiTriIntersect_FindE2xF2 {
struct NiTriIntersect {
    float geometry[44];
    float positionStart, positionEnd, positionDelta;
    float edgeProjections[6];
    float speedStart, speedEnd, speedDelta;
    float projectedAxes[21];
    float m_fNdF2;
    float edgeProducts[38];
    float m_fMdE2;
    float axisProducts[17];
    unsigned int m_uiAxis;
    float firstProjection[3], secondProjection[3];
    int firstOrder[3], secondOrder[3];
    float duration, contactTime;
    bool FindE2xF2();
};

static inline void sortProjection(float a, float b, float c, float* projection, int* order)
{
    if (b <= c) {
        if (a <= b) {
            projection[0] = a;
            projection[1] = b;
            projection[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            projection[0] = b;
            projection[1] = a;
            projection[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            projection[0] = b;
            projection[1] = c;
            projection[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            projection[0] = a;
            projection[1] = c;
            projection[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            projection[0] = c;
            projection[1] = a;
            projection[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            projection[0] = c;
            projection[1] = b;
            projection[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

static inline void saveProjections(NiTriIntersect* sweep, const float (&first)[3],
                                   const int (&firstOrder)[3], const float (&second)[3],
                                   const int (&secondOrder)[3])
{
    sweep->m_uiAxis = 0x400;
    memcpy_s(sweep->firstProjection, sizeof(first), first, sizeof(first));
    memcpy_s(sweep->firstOrder, sizeof(firstOrder), firstOrder, sizeof(firstOrder));
    memcpy_s(sweep->secondProjection, sizeof(second), second, sizeof(second));
    memcpy_s(sweep->secondOrder, sizeof(secondOrder), secondOrder, sizeof(secondOrder));
}

bool NiTriIntersect::FindE2xF2()
{
    positionDelta = positionEnd - positionStart;
    speedDelta = speedEnd - speedStart;
    float afPSort[3], afQSort[3];
    int aiPIndex[3], aiQIndex[3];
    sortProjection(0.0f, m_fNdF2, m_fNdF2, afPSort, aiPIndex);
    const float base = positionDelta;
    const float other = base - m_fMdE2;
    if (base <= other) {
        afQSort[0] = base;
        afQSort[1] = other;
        afQSort[2] = other;
        aiQIndex[0] = 0;
        aiQIndex[1] = 1;
        aiQIndex[2] = 2;
    } else {
        afQSort[0] = other;
        afQSort[1] = other;
        afQSort[2] = base;
        aiQIndex[0] = 1;
        aiQIndex[1] = 2;
        aiQIndex[2] = 0;
    }
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + duration * speedDelta > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / speedDelta;
        if (time > contactTime) {
            contactTime = time;
            saveProjections(this, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + duration * speedDelta >= afPSort[0]))
            return false;
        const float time = (afPSort[0] - afQSort[2]) / speedDelta;
        if (time > contactTime) {
            contactTime = time;
            saveProjections(this, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF2

// @f4 0x141bf82e0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1058
namespace ns_NiTriIntersect_FindMxF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    sweep->secondNormalSquared = sweep->secondNormal.dot(sweep->secondNormal);
    sweep->secondSideAxis = sweep->secondNormal.cross(sweep->secondEdge);
    sweep->thirdEdgeDelta = sweep->secondSideAxis.dot(sweep->firstEdge);
    sweep->fourthEdgeDelta = sweep->secondSideAxis.dot(sweep->otherFirstEdge);
    aiQIndex[0] = 0;
    aiQIndex[1] = 1;
    aiQIndex[2] = 2;
    sweep->secondOrigin = sweep->secondSideAxis.dot(sweep->displacement);
    sweep->secondSpeed = sweep->secondSideAxis.dot(sweep->relativeVelocity);
    afQSort[0] = sweep->secondOrigin;
    afQSort[1] = sweep->secondOrigin;
    afQSort[2] = sweep->secondOrigin + sweep->secondNormalSquared;
    const float a = 0.0f;
    const float b = sweep->thirdEdgeDelta;
    const float c = sweep->fourthEdgeDelta;
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->secondSpeed > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->secondSpeed >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF0

// @f4 0x141bf86a0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1086
namespace ns_NiTriIntersect_FindMxF1 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const NiPoint3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    NiPoint3 cross(const NiPoint3& b) const {
        NiPoint3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct NiTriIntersect {
    const NiPoint3* firstVertices[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* secondVertices[3];
    const NiPoint3* m_rkV1;
    NiPoint3 displacement, relativeVelocity, motionAxis;
    float m_fNxMdNxM;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    NiPoint3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned m_uiAxis;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        m_uiAxis = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
    bool FindMxF1();
};

bool NiTriIntersect::FindMxF1() {
    float afQSort[3];
    int aiQIndex[3];
    float afPSort[3];
    int aiPIndex[3];
    otherSecondSideAxes[0] = secondNormal.cross(otherSecondEdge);
    otherSecondEdgeDeltas[1] = otherSecondSideAxes[0].dot(firstEdge);
    otherSecondEdgeDeltas[2] = otherSecondSideAxes[0].dot(otherFirstEdge);
    aiQIndex[0] = 1;
    aiQIndex[1] = 0;
    aiQIndex[2] = 2;
    otherSecondOrigins[0] = otherSecondSideAxes[0].dot(displacement);
    otherSecondSpeeds[0] = otherSecondSideAxes[0].dot(relativeVelocity);
    afQSort[0] = otherSecondOrigins[0] - secondNormalSquared;
    afQSort[1] = otherSecondOrigins[0];
    afQSort[2] = otherSecondOrigins[0];
    const float a = 0.0f;
    const float b = otherSecondEdgeDeltas[1];
    const float c = otherSecondEdgeDeltas[2];
    sortProjections(a, b, c, afPSort, aiPIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + duration * otherSecondSpeeds[0] > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / otherSecondSpeeds[0];
        if (time > contactTime) {
            contactTime = time;
            recordContact(0x8000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + duration * otherSecondSpeeds[0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / otherSecondSpeeds[0];
        if (time > contactTime) {
            contactTime = time;
            recordContact(0x8000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF1

// @f4 0x141bf8a20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1113
namespace ns_NiTriIntersect_FindMxF2 {

static inline void sortProjections(float a, float b, float c,
                                   float (&moving)[3], int (&order)[3]) {
  if (b <= c) {
    if (a <= b) {
      moving[0] = a;
      moving[1] = b;
      moving[2] = c;
      order[0] = 0;
      order[1] = 1;
      order[2] = 2;
    } else if (a <= c) {
      moving[0] = b;
      moving[1] = a;
      moving[2] = c;
      order[0] = 1;
      order[1] = 0;
      order[2] = 2;
    } else {
      moving[0] = b;
      moving[1] = c;
      moving[2] = a;
      order[0] = 1;
      order[1] = 2;
      order[2] = 0;
    }
  } else {
    if (a <= c) {
      moving[0] = a;
      moving[1] = c;
      moving[2] = b;
      order[0] = 0;
      order[1] = 2;
      order[2] = 1;
    } else if (a <= b) {
      moving[0] = c;
      moving[1] = a;
      moving[2] = b;
      order[0] = 2;
      order[1] = 0;
      order[2] = 1;
    } else {
      moving[0] = c;
      moving[1] = b;
      moving[2] = a;
      order[0] = 2;
      order[1] = 1;
      order[2] = 0;
    }
  }
}

struct TriangleSweep {
  const Vector3 *firstVertices[3];
  const Vector3 *firstVelocity;
  const Vector3 *secondVertices[3];
  const Vector3 *secondVelocity;
  Vector3 displacement, relativeVelocity, motionAxis;
  float motionProjection;
  Vector3 edgeAxes[4];
  float axisProjections[6][3];
  Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis,
      otherFirstSideAxes[2];
  float firstNormalSquared, firstFaceProjections[5];
  float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
  float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
  Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis,
      otherSecondSideAxes[2];
  float secondNormalSquared, secondFaceProjections[5];
  float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
  float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
  unsigned contact;
  float stationaryProjection[3], movingProjection[3];
  int stationaryOrder[3], movingOrder[3];
  float duration, contactTime;

  void recordContact(unsigned side, const float (&stationary)[3],
                     const int (&fixedOrder)[3], const float (&moving)[3],
                     const int (&order)[3]) {
    contact = side;
    memcpy_s(stationaryProjection, sizeof(stationary), stationary,
             sizeof(stationary));
    memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder,
             sizeof(fixedOrder));
    memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
    memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
  }
};

// src: adjacent second-triangle tests and the third edge projection
bool TestSecondTriangleNormalCrossEdge2(TriangleSweep *sweep) {
  float afQSort[3];
  int aiQIndex[3];
  float afPSort[3];
  int aiPIndex[3];
  sweep->otherSecondEdgeDeltas[4] =
      sweep->otherSecondEdgeDeltas[1] - sweep->thirdEdgeDelta;
  sweep->otherSecondEdgeDeltas[5] =
      sweep->otherSecondEdgeDeltas[2] - sweep->fourthEdgeDelta;
  sweep->otherSecondOrigins[1] =
      sweep->otherSecondOrigins[0] - sweep->secondOrigin;
  sweep->otherSecondSpeeds[1] =
      sweep->otherSecondSpeeds[0] - sweep->secondSpeed;
  afQSort[1] = afQSort[0] =
      sweep->otherSecondOrigins[1] - sweep->secondNormalSquared;
  afQSort[2] = sweep->otherSecondOrigins[1];
  aiQIndex[0] = 1;
  aiQIndex[1] = 2;
  aiQIndex[2] = 0;
  const float a = 0.0f;
  const float b = sweep->otherSecondEdgeDeltas[4];
  const float c = sweep->otherSecondEdgeDeltas[5];
  sortProjections(a, b, c, afPSort, aiPIndex);
  if (afQSort[0] > afPSort[2]) {
    if (afQSort[0] + sweep->duration * sweep->otherSecondSpeeds[1] >
        afPSort[2])
      return false;
    const float time =
        (afPSort[2] - afQSort[0]) / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, afPSort, aiPIndex, afQSort,
                           aiQIndex);
    }
  } else if (!(afQSort[2] >= afPSort[0])) {
    if (!(afQSort[2] + sweep->duration * sweep->otherSecondSpeeds[1] >=
          afPSort[0]))
      return false;
    const float distance = afPSort[0] - afQSort[2];
    const float time = distance / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, afPSort, aiPIndex, afQSort,
                           aiQIndex);
    }
  }
  return true;
}
}   // namespace ns_NiTriIntersect_FindMxF2

// @f4 0x141bf8c90  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1140
namespace ns_NiTriIntersect_FindNxE0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->firstNormalSquared = sweep->firstNormal.dot(sweep->firstNormal);
    sweep->firstSideAxis = sweep->firstNormal.cross(sweep->firstEdge);
    sweep->firstEdgeDelta = sweep->firstSideAxis.dot(sweep->secondEdge);
    sweep->secondEdgeDelta = sweep->firstSideAxis.dot(sweep->otherSecondEdge);
    afPSort[0] = afPSort[1] = 0;
    aiPIndex[0] = 0;
    aiPIndex[1] = 1;
    aiPIndex[2] = 2;
    afPSort[2] = sweep->firstNormalSquared;
    sweep->firstOrigin = sweep->firstSideAxis.dot(sweep->displacement);
    sweep->firstSpeed = sweep->firstSideAxis.dot(sweep->relativeVelocity);
    const float a = sweep->firstOrigin;
    const float b = a + sweep->firstEdgeDelta;
    const float c = a + sweep->secondEdgeDelta;
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->firstSpeed > afPSort[2])
            return false;
        const float time = (afPSort[2] - afQSort[0]) / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->firstSpeed >= afPSort[0]))
            return false;
        const float distance = -afQSort[2];
        const float time = distance / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE0

// @f4 0x141bf9050  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1169
namespace ns_NiTriIntersect_FindNxE1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge1(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->otherFirstSideAxes[0] = sweep->firstNormal.cross(sweep->otherFirstEdge);
    sweep->otherFirstEdgeDeltas[1] = sweep->otherFirstSideAxes[0].dot(sweep->secondEdge);
    sweep->otherFirstEdgeDeltas[2] = sweep->otherFirstSideAxes[0].dot(sweep->otherSecondEdge);
    afPSort[1] = afPSort[2] = 0;
    aiPIndex[0] = 1;
    aiPIndex[1] = 0;
    aiPIndex[2] = 2;
    afPSort[0] = -sweep->firstNormalSquared;
    sweep->otherFirstOrigins[0] = sweep->otherFirstSideAxes[0].dot(sweep->displacement);
    sweep->otherFirstSpeeds[0] = sweep->otherFirstSideAxes[0].dot(sweep->relativeVelocity);
    const float a = sweep->otherFirstOrigins[0];
    const float b = a + sweep->otherFirstEdgeDeltas[1];
    const float c = a + sweep->otherFirstEdgeDeltas[2];
    sortProjections(a, b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->otherFirstSpeeds[0] > afPSort[2])
            return false;
        const float distance = -afQSort[0];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->otherFirstSpeeds[0] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE1

// @f4 0x141bf93e0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1197
namespace ns_NiTriIntersect_FindNxE2 {

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge2(TriangleSweep* sweep) {
    float afPSort[3];
    int aiPIndex[3];
    float afQSort[3];
    int aiQIndex[3];
    sweep->otherFirstEdgeDeltas[4] = sweep->otherFirstEdgeDeltas[1] - sweep->firstEdgeDelta;
    sweep->otherFirstEdgeDeltas[5] = sweep->otherFirstEdgeDeltas[2] - sweep->secondEdgeDelta;
    sweep->otherFirstOrigins[1] = sweep->otherFirstOrigins[0] - sweep->firstOrigin;
    sweep->otherFirstSpeeds[1] = sweep->otherFirstSpeeds[0] - sweep->firstSpeed;
    afPSort[1] = afPSort[0] = -sweep->firstNormalSquared;
    afPSort[2] = 0.0f;
    aiPIndex[0] = 1;
    aiPIndex[1] = 2;
    aiPIndex[2] = 0;
    const float c = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[5];
    const float b = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[4];
    sortProjections(sweep->otherFirstOrigins[1], b, c, afQSort, aiQIndex);
    if (afQSort[0] > afPSort[2]) {
        if (afQSort[0] + sweep->duration * sweep->otherFirstSpeeds[1] > afPSort[2])
            return false;
        const float distance = -afQSort[0];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    } else if (!(afQSort[2] >= afPSort[0])) {
        if (!(afQSort[2] + sweep->duration * sweep->otherFirstSpeeds[1] >= afPSort[0]))
            return false;
        const float distance = afPSort[0] - afQSort[2];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, afPSort, aiPIndex, afQSort, aiQIndex);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE2
