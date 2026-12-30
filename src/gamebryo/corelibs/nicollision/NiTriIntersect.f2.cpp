// Functions of gamebryo/corelibs/nicollision/NiTriIntersect in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include <string.h>
#include <float.h>

// @f4 0x141bf4360  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:86
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTriIntersect_Test {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// The zero vector (NiPoint3::ZERO).
extern const NiPoint3 NiPoint3_ZERO;
// The smallest squared length (or plane-normal component) treated as non-zero.
extern const float NiTriIntersect_ms_fEpsilon;

// Moving-triangle intersection: the separating-axis tests of two triangles, one moving with a constant velocity.
// src: PC_PDB_2019 (class and member function names); layout reasoned from the tests' reads
class NiTriIntersect {
public:
    bool Test(float fTime);

protected:
    bool TestN();
    bool TestM();
    bool TestE0xF0();
    bool TestE0xF1();
    bool TestE0xF2();
    bool TestE1xF0();
    bool TestE1xF1();
    bool TestE1xF2();
    bool TestE2xF0();
    bool TestE2xF1();
    bool TestE2xF2();
    bool TestMxF0();
    bool TestMxF1();
    bool TestMxF2();
    bool TestNxE0();
    bool TestNxE1();
    bool TestNxE2();

    unsigned char m_initialState[0x40];
    NiPoint3 m_kPosition;           // 0x40
    NiPoint3 m_kVelocity;           // 0x4c
    NiPoint3 m_kCross;              // 0x58
    float m_fCrossLengthSquared;    // 0x64
    unsigned char m_firstState[0x90];
    NiPoint3 m_kNormal;             // 0xf8
    unsigned char m_secondState[0x34];
    float m_fPlaneDistance;         // 0x138
    float m_fPlaneSpeed;            // 0x13c
    unsigned char m_thirdState[0x54];
    NiPoint3 m_kAxis;               // 0x194
    unsigned char m_axisState[0xac];
    float m_fTime;                  // 0x24c
};

// NiPoint3::Cross and NiPoint3::Dot (not in the shared header)
static inline NiPoint3 Cross(const NiPoint3& p, const NiPoint3& pt)
{
    return NiPoint3(p.y * pt.z - p.z * pt.y, p.z * pt.x - p.x * pt.z, p.x * pt.y - p.y * pt.x);
}
static inline float Dot(const NiPoint3& p, const NiPoint3& pt)
{
    return p.x * pt.x + p.y * pt.y + p.z * pt.z;
}

// src: PC_PDB_2019 0x141bf4360
bool NiTriIntersect::Test(float fTime)
{
    m_fTime = fTime;
    if (!TestN())
        return false;
    if (!TestM())
        return false;

    NiPoint3 kCross;
    kCross.x = m_kNormal.y * m_kAxis.z - m_kNormal.z * m_kAxis.y;
    kCross.y = m_kAxis.x * m_kNormal.z - m_kNormal.x * m_kAxis.z;
    kCross.z = m_kNormal.x * m_kAxis.y - m_kAxis.x * m_kNormal.y;
    m_kCross = kCross;
    float fLengthSquared = kCross.x * kCross.x;
    fLengthSquared += kCross.y * kCross.y;
    fLengthSquared += kCross.z * kCross.z;
    m_fCrossLengthSquared = fLengthSquared;
    if (m_fCrossLengthSquared > NiTriIntersect_ms_fEpsilon) {
        if (!TestE0xF0())
            return false;
        if (!TestE0xF1())
            return false;
        if (!TestE0xF2())
            return false;
        if (!TestE1xF0())
            return false;
        if (!TestE1xF1())
            return false;
        if (!TestE1xF2())
            return false;
        if (!TestE2xF0())
            return false;
        if (!TestE2xF1())
            return false;
        if (!TestE2xF2())
            return false;
    } else {
        // The triangles' planes are parallel: move to the time the planes meet, if they do.
        if (fabsf(m_fPlaneSpeed) > NiTriIntersect_ms_fEpsilon) {
            float t = -(m_fPlaneDistance / m_fPlaneSpeed);
            m_kPosition += t * m_kVelocity;
            m_kVelocity.x = NiPoint3_ZERO.x;
            m_kVelocity.y = NiPoint3_ZERO.y;
            m_kVelocity.z = NiPoint3_ZERO.z;
        }
        if (!TestMxF0())
            return false;
        if (!TestMxF1())
            return false;
        if (!TestMxF2())
            return false;
        if (!TestNxE0())
            return false;
        if (!TestNxE1())
            return false;
        if (!TestNxE2())
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_Test
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bf5010  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:440
namespace ns_NiTriIntersect_TestE0xF0 {

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

protected:
    bool TestE0xF0();
};

// src: PC_PDB_2019 0x141bf5010
bool NiTriIntersect::TestE0xF0()
{
    m_kE0xF0 = m_kE0.Cross(m_kF0);
    m_fE0xF0dD = m_kE0xF0 * m_kD;
    m_fE0xF0dW = m_kE0xF0 * m_kW;

    float fMin1, fMax1;
    float fR = -m_fNdF0;
    if (fR >= 0.0f) {
        fMin1 = 0.0f;
        fMax1 = fR;
    } else {
        fMin1 = fR;
        fMax1 = 0.0f;
    }

    float fMin0, fMax0;
    float fQ0 = m_fE0xF0dD;
    float fQ1 = m_fE0xF0dD;
    float fQ2 = m_fE0xF0dD + m_fMdE0;
    if (fQ2 >= fQ0) {
        if (fQ0 >= fQ1) { fMin0 = fQ1; fMax0 = fQ2; }
        else { fMin0 = fQ0; fMax0 = (fQ2 >= fQ1) ? fQ2 : fQ1; }
    } else {
        if (fQ2 >= fQ1) { fMin0 = fQ1; fMax0 = fQ0; }
        else { fMin0 = fQ2; fMax0 = (fQ1 >= fQ0) ? fQ1 : fQ0; }
    }

    if (fMin0 > fMax1) {
        if (m_fE0xF0dW * m_fTime + fMin0 > fMax1)
            return false;
    } else if (fMax0 < fMin1) {
        if (m_fE0xF0dW * m_fTime + fMax0 < fMin1)
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestE0xF0

// @f4 0x141bf5190  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:463
namespace ns_NiTriIntersect_TestE0xF1 {

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

protected:
    bool TestE0xF1();
};

// src: PC_PDB_2019 0x141bf5190
bool NiTriIntersect::TestE0xF1()
{
    m_kE0xF1 = m_kE0.Cross(m_kF1);
    m_fE0xF1dD = m_kE0xF1 * m_kD;
    m_fE0xF1dW = m_kE0xF1 * m_kW;

    float fMin1, fMax1;
    float fR = -m_fNdF1;
    if (fR >= 0.0f) {
        fMin1 = 0.0f;
        fMax1 = fR;
    } else {
        fMin1 = fR;
        fMax1 = 0.0f;
    }

    float fMin0, fMax0;
    float fA = m_fE0xF1dD - m_fMdE0;
    if (fA >= m_fE0xF1dD) {
        fMin0 = m_fE0xF1dD;
        fMax0 = fA;
    } else {
        fMin0 = fA;
        fMax0 = m_fE0xF1dD;
    }

    if (fMin0 > fMax1) {
        if (m_fE0xF1dW * m_fTime + fMin0 > fMax1)
            return false;
    } else if (fMax0 < fMin1) {
        if (m_fE0xF1dW * m_fTime + fMax0 < fMin1)
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestE0xF1

// @f4 0x141bf5310  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:486
namespace ns_NiTriIntersect_TestE0xF2 {
// src: PC_PDB_2019 0x141bf5310
// NiTriIntersect::TestE0xF2 -- separating-axis interval test for edge E0 vs F2

typedef struct {
public:
    char   pad0[0x98];
    float  m_fE0xF0dD; float m_fE0xF1dD; float m_fE0xF2dD;
    char   pad1[0xBC - 0xA4];
    float  m_fE0xF0dW; float m_fE0xF1dW; float m_fE0xF2dW;
    char   pad2[0x12C - 0xC8];
    float  m_fNdF0; float m_fNdF1; float m_fNdF2;
    char   pad3[0x1C8 - 0x138];
    float  m_fMdE0;
    char   pad4[0x24C - 0x1CC];
    float  m_fTime;

    inline void Sort(float fR0, float fR1, float& rfMin, float& rfMax);
    inline bool TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW);
protected:
    bool TestE0xF2();
} NiTriIntersect;

extern "C" { extern const __m128 xmm_80000000800000008000000080000000; }

inline void NiTriIntersect::Sort(float fR0, float fR1, float& rfMin, float& rfMax)
{
    if (fR1 >= fR0) { rfMin = fR0; rfMax = fR1; }
    else            { rfMin = fR1; rfMax = fR0; }
}

inline bool NiTriIntersect::TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW)
{
    if (fQMin > fPMax)
    {
        if (fQMin + m_fTime*fW > fPMax) return false;
    }
    else if (fQMax < fPMin)
    {
        if (fQMax + m_fTime*fW < fPMin) return false;
    }
    return true;
}

bool NiTriIntersect::TestE0xF2()
{
    m_fE0xF2dD = m_fE0xF1dD - m_fE0xF0dD;
    m_fE0xF2dW = m_fE0xF1dW - m_fE0xF0dW;
    m_fNdF2 = m_fNdF1 - m_fNdF0;

    float fPMin, fPMax, fQMin, fQMax;
    Sort(0.0f, -m_fNdF2, fPMin, fPMax);
    Sort(m_fE0xF2dD, m_fE0xF2dD - m_fMdE0, fQMin, fQMax);

    return TestIntervals(fPMin, fPMax, fQMin, fQMax, m_fE0xF2dW);
}
}   // namespace ns_NiTriIntersect_TestE0xF2

// @f4 0x141bf53d0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:509
namespace ns_NiTriIntersect_TestE1xF0 {

class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

protected:
    bool TestE1xF0();
};

// src: PC_PDB_2019 0x141bf53d0
bool NiTriIntersect::TestE1xF0()
{
    m_kE1xF0 = m_kE1.Cross(m_kF0);
    m_fE1xF0dD = m_kE1xF0 * m_kD;
    m_fE1xF0dW = m_kE1xF0 * m_kW;

    float fMin0, fMax0;
    if (m_fNdF0 >= 0.0f) {
        fMin0 = 0.0f;
        fMax0 = m_fNdF0;
    } else {
        fMin0 = m_fNdF0;
        fMax0 = 0.0f;
    }

    float fA = m_fE1xF0dD;
    float fB = m_fMdE1 + m_fE0xF0dD;
    float fMin1, fMax1;
    if (fB >= fA) {
        fMin1 = fA;
        fMax1 = fB;
    } else {
        fMin1 = fB;
        fMax1 = fA;
    }

    if (fMin1 > fMax0) {
        if (m_fE1xF0dW * m_fTime + fMin1 > fMax0)
            return false;
    } else if (fMax1 < fMin0) {
        if (m_fE1xF0dW * m_fTime + fMax1 < fMin0)
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestE1xF0

// @f4 0x141bf5560  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:532
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiTriIntersect_TestE1xF1 {
#define NIPOINT3_SPECIAL_MEMBERS

struct NiTriIntersect
{
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    uint32_t m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int32_t m_aiPIndex[3];
    int32_t m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

    bool TestE1xF1();
};

static inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

bool NiTriIntersect::TestE1xF1()
{
    NiPoint3 kE1xF1;
    kE1xF1.x = m_kE1.y * m_kF1.z - m_kE1.z * m_kF1.y;
    kE1xF1.y = m_kE1.z * m_kF1.x - m_kE1.x * m_kF1.z;
    kE1xF1.z = m_kE1.x * m_kF1.y - m_kE1.y * m_kF1.x;
    m_kE1xF1.x = kE1xF1.x;
    m_kE1xF1.z = kE1xF1.z;
    (&m_kE1xF1.y)[0] = kE1xF1.y;
    m_fE1xF1dD = Dot(kE1xF1, m_kD);
    m_fE1xF1dW = Dot(m_kE1xF1, m_kW);

    float fMin0, fMax0;
    if (m_fNdF1 >= 0.0f)
    {
        fMin0 = 0.0f;
        fMax0 = m_fNdF1;
    }
    else
    {
        fMin0 = m_fNdF1;
        fMax0 = 0.0f;
    }

    float fMin1, fMax1;
    float fTemp = m_fE1xF1dD - m_fMdE1;
    if (fTemp >= m_fE1xF1dD)
    {
        fMin1 = m_fE1xF1dD;
        fMax1 = fTemp;
    }
    else
    {
        fMin1 = fTemp;
        fMax1 = m_fE1xF1dD;
    }

    if (fMin1 > fMax0)
    {
        if (m_fE1xF1dW * m_fTime + fMin1 > fMax0)
            return false;
    }
    else if (fMax1 < fMin0)
    {
        if (m_fE1xF1dW * m_fTime + fMax1 < fMin0)
            return false;
    }

    return true;
}
}   // namespace ns_NiTriIntersect_TestE1xF1
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bf56e0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:555
struct Cls {
    uint8_t unk00[0xa4];
    float f0a4;
    float f0a8;
    float f0ac;
    uint8_t unk0b0[0x18];
    float f0c8;
    float f0cc;
    float f0d0;
    uint8_t unk0d4[0x60];
    float f134;
    uint8_t unk138[0x94];
    float f1cc;
    uint8_t unk1d0[0x7c];
    float f24c;
};

extern "C" bool NiTriIntersect_TestE1xF2(Cls* self)
{
    float xmm2 = self->f0a8;
    float xmm0 = self->f0cc;
    float xmm3 = self->f134;
    float xmm1 = 0.0f;
    xmm2 = xmm2 - self->f0a4;
    xmm0 = xmm0 - self->f0c8;
    self->f0ac = xmm2;
    self->f0d0 = xmm0;
    float xmm4;
    if (xmm3 >= xmm1) {
        xmm4 = xmm1;
    } else {
        xmm4 = xmm3;
        xmm3 = xmm1;
    }
    xmm1 = xmm2 - self->f1cc;
    float xmm5;
    if (xmm1 >= xmm2) {
        xmm5 = xmm2;
    } else {
        xmm5 = xmm1;
        xmm1 = xmm2;
    }
    if (xmm5 > xmm3) {
        xmm0 = xmm0 * self->f24c;
        xmm0 = xmm0 + xmm5;
        if (xmm0 > xmm3) {
            return false;
        }
    } else {
        if (xmm1 >= xmm4) {
            return true;
        }
        xmm0 = xmm0 * self->f24c;
        xmm0 = xmm0 + xmm1;
        if (xmm0 < xmm4) {
            return false;
        }
    }
    return true;
}

// @f4 0x141bf5780  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:577
struct MotionState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    float unk98;
    uint32_t unk9c;
    uint32_t unka0;
    float unkA4;
    uint64_t unka8;
    float unkB0;
    uint32_t unkb4;
    uint32_t unkb8;
    float unkBC;
    uint64_t unkc0;
    float unkC8;
    uint32_t unkcc;
    uint32_t unkd0;
    float unkD4;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    float unk12C;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    float unk1C8;
    float unk1CC;
    float unk1D0;
    uint32_t unk1d4;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint32_t unk248;
    float unk24C;
};

bool NiTriIntersect_TestE2xF0(MotionState* object)
{
    float v0 = object->unkA4 - object->unk98;
    float v1 = object->unkC8 - object->unkBC;
    float v2 = object->unk1CC - object->unk1C8;
    float limit = object->unk12C;

    object->unkB0 = v0;
    object->unkD4 = v1;
    object->unk1D0 = v2;

    float upper = limit;
    float lower;
    if (limit >= 0.0f) {
        lower = 0.0f;
    } else {
        lower = limit;
        upper = 0.0f;
    }

    float sum = v2 + v0;
    float mx = sum;
    float mn;
    if (sum >= v0) {
        mn = v0;
    } else {
        mn = sum;
        mx = v0;
    }

    if (mn > upper) {
        if (v1 * object->unk24C + mn > upper)
            return false;
    } else if (mx < lower) {
        if (v1 * object->unk24C + mx < lower)
            return false;
    }
    return true;
}

// @f4 0x141bf58d0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:622
namespace ns_NiTriIntersect_TestE2xF2 {
class NiTriIntersect {
protected:
    bool TestE2xF2();
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;
};

// src: PC_PDB_2019 0x141bf58d0
bool NiTriIntersect::TestE2xF2()
{
    m_fE2xF2dD = m_fE2xF1dD - m_fE2xF0dD;
    m_fE2xF2dW = m_fE2xF1dW - m_fE2xF0dW;

    float fMin0, fMax0;
    if (m_fNdF2 >= 0.0f) {
        fMin0 = 0.0f;
        fMax0 = m_fNdF2;
    } else {
        fMin0 = m_fNdF2;
        fMax0 = 0.0f;
    }

    float fMin1, fMax1;
    float fDiff = m_fE2xF2dD - m_fMdE2;
    if (fDiff >= m_fE2xF2dD) {
        fMin1 = m_fE2xF2dD;
        fMax1 = fDiff;
    } else {
        fMin1 = fDiff;
        fMax1 = m_fE2xF2dD;
    }

    if (fMin1 > fMax0) {
        if (m_fE2xF2dW * m_fTime + fMin1 > fMax0)
            return false;
    } else if (fMax1 < fMin0) {
        if (m_fE2xF2dW * m_fTime + fMax1 < fMin0)
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestE2xF2

// @f4 0x141bf5dd0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:691
namespace ns_NiTriIntersect_TestMxF2 {
// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
protected:
    bool TestMxF2();
    // src: Gamebryo 2.6 NiTriIntersect.cpp (Sort, TestIntervals)
    static void Sort(float fR0, float fR1, float fR2, float& rfMin, float& rfMax)
    {
        if (fR2 >= fR1)
        {
            if (fR1 >= fR0)
            {
                rfMin = fR0;
                rfMax = fR2;
            }
            else if (fR2 >= fR0)
            {
                rfMin = fR1;
                rfMax = fR2;
            }
            else
            {
                rfMin = fR1;
                rfMax = fR0;
            }
        }
        else
        {
            if (fR2 >= fR0)
            {
                rfMin = fR0;
                rfMax = fR1;
            }
            else if (fR1 >= fR0)
            {
                rfMin = fR2;
                rfMax = fR1;
            }
            else
            {
                rfMin = fR2;
                rfMax = fR0;
            }
        }
    }
    bool TestIntervals(float fPMin, float fPMax, float fQMin, float fQMax, float fW)
    {
        if (fQMin > fPMax)
        {
            if (fQMin + m_fTime * fW > fPMax)
                return false;
        }
        else if (fQMax < fPMin)
        {
            if (fQMax + m_fTime * fW < fPMin)
                return false;
        }
        return true;
    }
public:
    const NiPoint3* m_apkP[3];   // 0x0
    const NiPoint3& m_rkV0;   // 0x18
    const NiPoint3* m_apkQ[3];   // 0x20
    const NiPoint3& m_rkV1;   // 0x38
    NiPoint3 m_kD;   // 0x40
    NiPoint3 m_kW;   // 0x4c
    NiPoint3 m_kNxM;   // 0x58
    float m_fNxMdNxM;   // 0x64
    NiPoint3 m_kE0xF0;   // 0x68
    NiPoint3 m_kE0xF1;   // 0x74
    NiPoint3 m_kE1xF0;   // 0x80
    NiPoint3 m_kE1xF1;   // 0x8c
    float m_fE0xF0dD;   // 0x98
    float m_fE0xF1dD;   // 0x9c
    float m_fE0xF2dD;   // 0xa0
    float m_fE1xF0dD;   // 0xa4
    float m_fE1xF1dD;   // 0xa8
    float m_fE1xF2dD;   // 0xac
    float m_fE2xF0dD;   // 0xb0
    float m_fE2xF1dD;   // 0xb4
    float m_fE2xF2dD;   // 0xb8
    float m_fE0xF0dW;   // 0xbc
    float m_fE0xF1dW;   // 0xc0
    float m_fE0xF2dW;   // 0xc4
    float m_fE1xF0dW;   // 0xc8
    float m_fE1xF1dW;   // 0xcc
    float m_fE1xF2dW;   // 0xd0
    float m_fE2xF0dW;   // 0xd4
    float m_fE2xF1dW;   // 0xd8
    float m_fE2xF2dW;   // 0xdc
    NiPoint3 m_kE0;   // 0xe0
    NiPoint3 m_kE1;   // 0xec
    NiPoint3 m_kN;   // 0xf8
    NiPoint3 m_kNxE0;   // 0x104
    NiPoint3 m_kNxE1;   // 0x110
    NiPoint3 m_kNxE2;   // 0x11c
    float m_fNdN;   // 0x128
    float m_fNdF0;   // 0x12c
    float m_fNdF1;   // 0x130
    float m_fNdF2;   // 0x134
    float m_fNdD;   // 0x138
    float m_fNdW;   // 0x13c
    float m_fNxE0dD;   // 0x140
    float m_fNxE1dD;   // 0x144
    float m_fNxE2dD;   // 0x148
    float m_fNxE0dW;   // 0x14c
    float m_fNxE1dW;   // 0x150
    float m_fNxE2dW;   // 0x154
    float m_fNxE0dF0;   // 0x158
    float m_fNxE0dF1;   // 0x15c
    float m_fNxE0dF2;   // 0x160
    float m_fNxE1dF0;   // 0x164
    float m_fNxE1dF1;   // 0x168
    float m_fNxE1dF2;   // 0x16c
    float m_fNxE2dF0;   // 0x170
    float m_fNxE2dF1;   // 0x174
    float m_fNxE2dF2;   // 0x178
    NiPoint3 m_kF0;   // 0x17c
    NiPoint3 m_kF1;   // 0x188
    NiPoint3 m_kM;   // 0x194
    NiPoint3 m_kMxF0;   // 0x1a0
    NiPoint3 m_kMxF1;   // 0x1ac
    NiPoint3 m_kMxF2;   // 0x1b8
    float m_fMdM;   // 0x1c4
    float m_fMdE0;   // 0x1c8
    float m_fMdE1;   // 0x1cc
    float m_fMdE2;   // 0x1d0
    float m_fMdD;   // 0x1d4
    float m_fMdW;   // 0x1d8
    float m_fMxF0dD;   // 0x1dc
    float m_fMxF1dD;   // 0x1e0
    float m_fMxF2dD;   // 0x1e4
    float m_fMxF0dW;   // 0x1e8
    float m_fMxF1dW;   // 0x1ec
    float m_fMxF2dW;   // 0x1f0
    float m_fMxF0dE0;   // 0x1f4
    float m_fMxF0dE1;   // 0x1f8
    float m_fMxF0dE2;   // 0x1fc
    float m_fMxF1dE0;   // 0x200
    float m_fMxF1dE1;   // 0x204
    float m_fMxF1dE2;   // 0x208
    float m_fMxF2dE0;   // 0x20c
    float m_fMxF2dE1;   // 0x210
    float m_fMxF2dE2;   // 0x214
    unsigned int m_uiAxis;   // 0x218
    float m_afPSort[3];   // 0x21c
    float m_afQSort[3];   // 0x228
    int m_aiPIndex[3];   // 0x234
    int m_aiQIndex[3];   // 0x240
    float m_fTime;   // 0x24c
    float m_fIntrTime;   // 0x250
    NiPoint3 m_kIntrPt;   // 0x254
};

// src: Gamebryo 2.6 NiTriIntersect.cpp TestMxF2; PC_PDB_2019 0x141bf5dd0
bool NiTriIntersect::TestMxF2()
{
    m_fMxF2dE0 = m_fMxF1dE0 - m_fMxF0dE0;
    m_fMxF2dE1 = m_fMxF1dE1 - m_fMxF0dE1;
    m_fMxF2dD = m_fMxF1dD - m_fMxF0dD;
    m_fMxF2dW = m_fMxF1dW - m_fMxF0dW;

    float fPMin, fPMax;
    Sort(0.0f, m_fMxF2dE0, m_fMxF2dE1, fPMin, fPMax);

    return TestIntervals(fPMin, fPMax, m_fMxF2dD - m_fMdM, m_fMxF2dD, m_fMxF2dW);
}
}   // namespace ns_NiTriIntersect_TestMxF2

// @f4 0x141bf7140  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:883
namespace ns_NiTriIntersect_FindE0xF2 {

// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
public:
    // src: Gamebryo 2.6 NiTriIntersect.h (separating-axis flags)
    enum { AXIS_E0xF2 = 0x00000010 };

protected:
    bool FindE0xF2();
    // src: Gamebryo 2.6 NiTriIntersect.cpp (Sort with indices, FindIntervals)
    static void Sort(float fR0, float fR1, float fR2, float afSort[3], int aiIndex[3])
    {
        if (fR2 >= fR1)
        {
            if (fR1 >= fR0)
            {
                afSort[0] = fR0; afSort[1] = fR1; afSort[2] = fR2;
                aiIndex[0] = 0; aiIndex[1] = 1; aiIndex[2] = 2;
            }
            else if (fR2 >= fR0)
            {
                afSort[0] = fR1; afSort[1] = fR0; afSort[2] = fR2;
                aiIndex[0] = 1; aiIndex[1] = 0; aiIndex[2] = 2;
            }
            else
            {
                afSort[0] = fR1; afSort[1] = fR2; afSort[2] = fR0;
                aiIndex[0] = 1; aiIndex[1] = 2; aiIndex[2] = 0;
            }
        }
        else
        {
            if (fR2 >= fR0)
            {
                afSort[0] = fR0; afSort[1] = fR2; afSort[2] = fR1;
                aiIndex[0] = 0; aiIndex[1] = 2; aiIndex[2] = 1;
            }
            else if (fR1 >= fR0)
            {
                afSort[0] = fR2; afSort[1] = fR0; afSort[2] = fR1;
                aiIndex[0] = 2; aiIndex[1] = 0; aiIndex[2] = 1;
            }
            else
            {
                afSort[0] = fR2; afSort[1] = fR1; afSort[2] = fR0;
                aiIndex[0] = 2; aiIndex[1] = 1; aiIndex[2] = 0;
            }
        }
    }
    bool FindIntervals(unsigned int uiAxis, float afPSort[3], int aiPIndex[3],
        float afQSort[3], int aiQIndex[3], float fW)
    {
        float fTmp;
        unsigned int uiDestSize3Floats = 3 * sizeof(float);
        unsigned int uiDestSize3Ints = 3 * sizeof(int);
        if (afQSort[0] > afPSort[2])
        {
            if (afQSort[0] + m_fTime * fW > afPSort[2])
                return false;
            fTmp = (afPSort[2] - afQSort[0]) / fW;
            if (fTmp > m_fIntrTime)
            {
                m_fIntrTime = fTmp;
                m_uiAxis = uiAxis;
                memcpy_s(m_afPSort, uiDestSize3Floats, afPSort, uiDestSize3Floats);
                memcpy_s(m_aiPIndex, uiDestSize3Ints, aiPIndex, uiDestSize3Ints);
                memcpy_s(m_afQSort, uiDestSize3Floats, afQSort, uiDestSize3Floats);
                memcpy_s(m_aiQIndex, uiDestSize3Ints, aiQIndex, uiDestSize3Ints);
            }
        }
        else if (afQSort[2] < afPSort[0])
        {
            if (afQSort[2] + m_fTime * fW < afPSort[0])
                return false;
            fTmp = (afPSort[0] - afQSort[2]) / fW;
            if (fTmp > m_fIntrTime)
            {
                m_fIntrTime = fTmp;
                m_uiAxis = uiAxis;
                memcpy_s(m_afPSort, uiDestSize3Floats, afPSort, uiDestSize3Floats);
                memcpy_s(m_aiPIndex, uiDestSize3Ints, aiPIndex, uiDestSize3Ints);
                memcpy_s(m_afQSort, uiDestSize3Floats, afQSort, uiDestSize3Floats);
                memcpy_s(m_aiQIndex, uiDestSize3Ints, aiQIndex, uiDestSize3Ints);
            }
        }
        return true;
    }
public:
    const NiPoint3* m_apkP[3];   // 0x0
    const NiPoint3& m_rkV0;   // 0x18
    const NiPoint3* m_apkQ[3];   // 0x20
    const NiPoint3& m_rkV1;   // 0x38
    NiPoint3 m_kD;   // 0x40
    NiPoint3 m_kW;   // 0x4c
    NiPoint3 m_kNxM;   // 0x58
    float m_fNxMdNxM;   // 0x64
    NiPoint3 m_kE0xF0;   // 0x68
    NiPoint3 m_kE0xF1;   // 0x74
    NiPoint3 m_kE1xF0;   // 0x80
    NiPoint3 m_kE1xF1;   // 0x8c
    float m_fE0xF0dD;   // 0x98
    float m_fE0xF1dD;   // 0x9c
    float m_fE0xF2dD;   // 0xa0
    float m_fE1xF0dD;   // 0xa4
    float m_fE1xF1dD;   // 0xa8
    float m_fE1xF2dD;   // 0xac
    float m_fE2xF0dD;   // 0xb0
    float m_fE2xF1dD;   // 0xb4
    float m_fE2xF2dD;   // 0xb8
    float m_fE0xF0dW;   // 0xbc
    float m_fE0xF1dW;   // 0xc0
    float m_fE0xF2dW;   // 0xc4
    float m_fE1xF0dW;   // 0xc8
    float m_fE1xF1dW;   // 0xcc
    float m_fE1xF2dW;   // 0xd0
    float m_fE2xF0dW;   // 0xd4
    float m_fE2xF1dW;   // 0xd8
    float m_fE2xF2dW;   // 0xdc
    NiPoint3 m_kE0;   // 0xe0
    NiPoint3 m_kE1;   // 0xec
    NiPoint3 m_kN;   // 0xf8
    NiPoint3 m_kNxE0;   // 0x104
    NiPoint3 m_kNxE1;   // 0x110
    NiPoint3 m_kNxE2;   // 0x11c
    float m_fNdN;   // 0x128
    float m_fNdF0;   // 0x12c
    float m_fNdF1;   // 0x130
    float m_fNdF2;   // 0x134
    float m_fNdD;   // 0x138
    float m_fNdW;   // 0x13c
    float m_fNxE0dD;   // 0x140
    float m_fNxE1dD;   // 0x144
    float m_fNxE2dD;   // 0x148
    float m_fNxE0dW;   // 0x14c
    float m_fNxE1dW;   // 0x150
    float m_fNxE2dW;   // 0x154
    float m_fNxE0dF0;   // 0x158
    float m_fNxE0dF1;   // 0x15c
    float m_fNxE0dF2;   // 0x160
    float m_fNxE1dF0;   // 0x164
    float m_fNxE1dF1;   // 0x168
    float m_fNxE1dF2;   // 0x16c
    float m_fNxE2dF0;   // 0x170
    float m_fNxE2dF1;   // 0x174
    float m_fNxE2dF2;   // 0x178
    NiPoint3 m_kF0;   // 0x17c
    NiPoint3 m_kF1;   // 0x188
    NiPoint3 m_kM;   // 0x194
    NiPoint3 m_kMxF0;   // 0x1a0
    NiPoint3 m_kMxF1;   // 0x1ac
    NiPoint3 m_kMxF2;   // 0x1b8
    float m_fMdM;   // 0x1c4
    float m_fMdE0;   // 0x1c8
    float m_fMdE1;   // 0x1cc
    float m_fMdE2;   // 0x1d0
    float m_fMdD;   // 0x1d4
    float m_fMdW;   // 0x1d8
    float m_fMxF0dD;   // 0x1dc
    float m_fMxF1dD;   // 0x1e0
    float m_fMxF2dD;   // 0x1e4
    float m_fMxF0dW;   // 0x1e8
    float m_fMxF1dW;   // 0x1ec
    float m_fMxF2dW;   // 0x1f0
    float m_fMxF0dE0;   // 0x1f4
    float m_fMxF0dE1;   // 0x1f8
    float m_fMxF0dE2;   // 0x1fc
    float m_fMxF1dE0;   // 0x200
    float m_fMxF1dE1;   // 0x204
    float m_fMxF1dE2;   // 0x208
    float m_fMxF2dE0;   // 0x20c
    float m_fMxF2dE1;   // 0x210
    float m_fMxF2dE2;   // 0x214
    unsigned int m_uiAxis;   // 0x218
    float m_afPSort[3];   // 0x21c
    float m_afQSort[3];   // 0x228
    int m_aiPIndex[3];   // 0x234
    int m_aiQIndex[3];   // 0x240
    float m_fTime;   // 0x24c
    float m_fIntrTime;   // 0x250
    NiPoint3 m_kIntrPt;   // 0x254
};

// src: Gamebryo 2.6 NiTriIntersect.cpp:844 FindE0xF2; PC_PDB_2019 0x141bf7140
bool NiTriIntersect::FindE0xF2()
{
    m_fE0xF2dD = m_fE0xF1dD - m_fE0xF0dD;
    m_fE0xF2dW = m_fE0xF1dW - m_fE0xF0dW;
    m_fNdF2 = m_fNdF1 - m_fNdF0;

    float afPSort[3], afQSort[3];
    int aiPIndex[3], aiQIndex[3];
    Sort(0.0f, 0.0f, -m_fNdF2, afPSort, aiPIndex);
    float fQ1 = m_fE0xF2dD - m_fMdE0;
    Sort(m_fE0xF2dD, fQ1, fQ1, afQSort, aiQIndex);

    return FindIntervals(AXIS_E0xF2, afPSort, aiPIndex, afQSort, aiQIndex, m_fE0xF2dW);
}
}   // namespace ns_NiTriIntersect_FindE0xF2

// @f4 0x141bf79a0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:959
namespace ns_NiTriIntersect_FindE1xF2 {
// src: PC_PDB_2019 0x141bf79a0
// The triangle/triangle intersection state of Gamebryo's collision library: the points P and Q, the
// plane normals N and M and the edge/face distances are all precomputed by NiTriIntersect::Find.
class NiTriIntersect {
protected:
    enum {
        AXIS_NONE = 0x0,
        AXIS_N = 0x1,
        AXIS_M = 0x2,
        AXIS_E0xF0 = 0x4,
        AXIS_E0xF1 = 0x8,
        AXIS_E0xF2 = 0x10,
        AXIS_E1xF0 = 0x20,
        AXIS_E1xF1 = 0x40,
        AXIS_E1xF2 = 0x80,
        AXIS_E2xF0 = 0x100,
        AXIS_E2xF1 = 0x200,
        AXIS_E2xF2 = 0x400,
        AXIS_NxE0 = 0x800,
        AXIS_NxE1 = 0x1000,
        AXIS_NxE2 = 0x2000,
        AXIS_MxF0 = 0x4000,
        AXIS_MxF1 = 0x8000,
        AXIS_MxF2 = 0x10000
    };

    const NiPoint3* m_apkP[3];
    const NiPoint3* m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3* m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

    bool FindE1xF2();
};

// Intersection of edge E1 of the reference triangle with face F2 of the other triangle. The distances
// of the edge end points and of the face plane are sorted per axis, the overlap is clipped against the
// face at the current time step, and the first hit that beats the remembered time is kept.
bool NiTriIntersect::FindE1xF2()
{
    // The sorted values and, for each, which of the three input values it came from.
    float afPSort[4];
    int aiPIndex[4];
    struct {
        float afQSort[4];
        int aiQIndex[4];
    } kQSort;

    m_fE1xF2dD = m_fE1xF1dD - m_fE1xF0dD;
    m_fE1xF2dW = m_fE1xF1dW - m_fE1xF0dW;

    // The three P distances are (0, m_fNdF2, 0), so the middle one is always zero.
    if (!(m_fNdF2 > 0.0f))
    {
        afPSort[2] = 0.0f;
        aiPIndex[2] = 2;
        if (m_fNdF2 >= 0.0f)
        {
            afPSort[0] = 0.0f;
            afPSort[1] = m_fNdF2;
            aiPIndex[0] = 0;
            aiPIndex[1] = 1;
        }
        else
        {
            afPSort[0] = m_fNdF2;
            afPSort[1] = 0.0f;
            aiPIndex[0] = 1;
            aiPIndex[1] = 0;
        }
    }
    else
    {
        afPSort[0] = 0.0f;
        afPSort[1] = 0.0f;
        afPSort[2] = m_fNdF2;
        aiPIndex[0] = 0;
        aiPIndex[1] = 2;
        aiPIndex[2] = 1;
    }

    // Of the Q distances the middle one is always E1xF2dD - MdE1.
    kQSort.afQSort[1] = m_fE1xF2dD - m_fMdE1;
    if (kQSort.afQSort[1] >= m_fE1xF2dD)
    {
        kQSort.afQSort[0] = m_fE1xF2dD;
        kQSort.afQSort[2] = kQSort.afQSort[1];
        kQSort.aiQIndex[0] = 0;
        kQSort.aiQIndex[1] = 1;
        kQSort.aiQIndex[2] = 2;
    }
    else
    {
        kQSort.afQSort[0] = kQSort.afQSort[1];
        kQSort.afQSort[2] = m_fE1xF2dD;
        kQSort.aiQIndex[0] = 1;
        kQSort.aiQIndex[1] = 2;
        kQSort.aiQIndex[2] = 0;
    }

    // Clip the Q interval against the P interval; a miss on either side is a rejection.
    if (kQSort.afQSort[0] > afPSort[2])
    {
        if (m_fE1xF2dW * m_fTime + kQSort.afQSort[0] > afPSort[2])
            return false;
        float fIntrTime = (afPSort[2] - kQSort.afQSort[0]) / m_fE1xF2dW;
        if (fIntrTime > m_fIntrTime)
        {
            m_fIntrTime = fIntrTime;
            m_uiAxis = AXIS_E1xF2;
            memcpy_s(m_afPSort, sizeof(m_afPSort), afPSort, sizeof(m_afPSort));
            memcpy_s(m_aiPIndex, sizeof(m_aiPIndex), aiPIndex, sizeof(m_aiPIndex));
            memcpy_s(m_afQSort, sizeof(m_afQSort), kQSort.afQSort, sizeof(m_afQSort));
            memcpy_s(m_aiQIndex, sizeof(m_aiQIndex), kQSort.aiQIndex, sizeof(m_aiQIndex));
        }
    }
    else if (kQSort.afQSort[2] < afPSort[0])
    {
        if (m_fE1xF2dW * m_fTime + kQSort.afQSort[2] < afPSort[0])
            return false;
        float fIntrTime = (afPSort[0] - kQSort.afQSort[2]) / m_fE1xF2dW;
        if (fIntrTime > m_fIntrTime)
        {
            m_fIntrTime = fIntrTime;
            m_uiAxis = AXIS_E1xF2;
            memcpy_s(m_afPSort, sizeof(m_afPSort), afPSort, sizeof(m_afPSort));
            memcpy_s(m_aiPIndex, sizeof(m_aiPIndex), aiPIndex, sizeof(m_aiPIndex));
            memcpy_s(m_afQSort, sizeof(m_afQSort), kQSort.afQSort, sizeof(m_afQSort));
            memcpy_s(m_aiQIndex, sizeof(m_aiQIndex), kQSort.aiQIndex, sizeof(m_aiQIndex));
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF2

// @f4 0x141bf9680  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1229
namespace ns_NiTriIntersect_PEdgeQEdgeIntersect {
struct ContactVector {
    float x, y, z;

    ContactVector() {}
    ContactVector(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    ContactVector &operator=(const ContactVector &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    ContactVector operator+(const ContactVector &b) const {
        ContactVector v;
        v.x = x + b.x;
        v.y = y + b.y;
        v.z = z + b.z;
        return v;
    }
    ContactVector operator-(const ContactVector &b) const {
        return ContactVector(x - b.x, y - b.y, z - b.z);
    }
    ContactVector operator*(float s) const {
        ContactVector v;
        v.x = x * s;
        v.y = y * s;
        v.z = z * s;
        return v;
    }
    float dot(const ContactVector &b) const { return x * b.x + y * b.y + z * b.z; }
};

struct TriangleContactQuery {
    const ContactVector *firstVertices[3], *firstVelocity, *secondVertices[3], *secondVelocity;
    ContactVector displacement, relativeVelocity, motionAxis;
    float motionProjection;
    ContactVector edgeAxes[4];
    float axisProjections[6][3];
    ContactVector firstEdge, secondEdge, normal, sideAxes[3];
    float normalSquared, faceProjections[20];
    ContactVector otherEdges[2], separatingAxis, otherSideAxes[3];
    float otherNormalSquared, edgeProjection[2], otherFaceProjections[18];
    int contactSide;
    float intervals[6];
    int vertexIndices[6];
    float duration, time;
    ContactVector point;
};

extern float NiTriIntersect_ms_fEpsilon;

// src: reasoned from the swept triangle edge-contact calculation
void FindSweptEdgeContact(TriangleContactQuery* q, const ContactVector& rkP0, const ContactVector& rkP1,
                          const ContactVector& rkQ0, const ContactVector& rkQ1)
{
    ContactVector edge = rkP1 - rkP0;
    ContactVector offset = q->relativeVelocity * q->time;
    ContactVector delta = (rkQ0 + offset) - rkP0;
    float denominator = q->separatingAxis.dot(edge);
    if (fabsf(denominator) > NiTriIntersect_ms_fEpsilon) {
        float t = q->separatingAxis.dot(delta) / denominator;
        q->point = (rkP0 + *q->firstVelocity * q->time) + edge * t;
    } else {
        ContactVector endDelta = (rkQ1 + offset) - rkP1;
        float first = edge.dot(delta);
        float second = edge.dot(endDelta);
        if (first <= second) {
            if (first >= 0.0f)
                q->point = rkQ0 + *q->secondVelocity * q->time;
            else
                q->point = rkP0 + *q->firstVelocity * q->time;
        } else {
            if (second >= 0.0f)
                q->point = rkQ1 + *q->secondVelocity * q->time;
            else
                q->point = rkP0 + *q->firstVelocity * q->time;
        }
    }
}
}   // namespace ns_NiTriIntersect_PEdgeQEdgeIntersect

// @f4 0x141bf9a20  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1284
namespace ns_NiTriIntersect_PEdgeQFaceIntersect {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    NiPoint3 &operator=(const NiPoint3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &b) const {
        NiPoint3 v;
        v.x = x + b.x;
        v.y = y + b.y;
        v.z = z + b.z;
        return v;
    }
    NiPoint3 operator-(const NiPoint3 &b) const {
        NiPoint3 v;
        v.x = x - b.x;
        v.y = y - b.y;
        v.z = z - b.z;
        return v;
    }
    NiPoint3 operator*(float s) const {
        NiPoint3 v;
        v.x = x * s;
        v.y = y * s;
        v.z = z * s;
        return v;
    }
    NiPoint3 cross(const NiPoint3 &b) const {
        return NiPoint3(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    float dot(const NiPoint3 &b) const { return x * b.x + y * b.y + z * b.z; }
};

struct NiTriIntersect {
    const NiPoint3 *firstVertices[3];
    const NiPoint3 *m_rkV0;
    const NiPoint3 *secondVertices[3];
    const NiPoint3 *m_rkV1;
    NiPoint3 displacement, relativeVelocity;
    unsigned char axes[0xa0];
    NiPoint3 m_kM;
    unsigned char projections[0x28];
    float edgeProjection[2];
    unsigned char remainingProjections[0x48];
    NiPoint3 firstEdge, secondEdge, normal;
    unsigned char sideAxes[0x24];
    float m_fNdN;
    unsigned char intervalState[0x88];
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;
    void PEdgeQFaceIntersect(const NiPoint3 &a, const NiPoint3 &b);
};

extern float NiTriIntersect_ms_fEpsilon;

void NiTriIntersect::PEdgeQFaceIntersect(const NiPoint3 &rkP0, const NiPoint3 &rkP1) {
    NiPoint3 origin = *secondVertices[0] + relativeVelocity * m_fIntrTime;
    NiPoint3 d = rkP0 - origin;
    float u = -normal.dot(secondEdge.cross(d));
    if (u >= 0.0f) {
        float v = normal.dot(firstEdge.cross(d));
        if (v >= 0.0f && u + v <= m_fNdN) {
            m_kIntrPt = rkP0 + *m_rkV0 * m_fIntrTime;
            return;
        }
    }
    NiPoint3 e = rkP1 - origin;
    u = -normal.dot(secondEdge.cross(e));
    if (u >= 0.0f) {
        float v = normal.dot(firstEdge.cross(e));
        if (v >= 0.0f && u + v <= m_fNdN) {
            m_kIntrPt = rkP1 + *m_rkV0 * m_fIntrTime;
            return;
        }
    }
    if (edgeProjection[0] > NiTriIntersect_ms_fEpsilon) {
        float p = d.dot(m_kM);
        if (p >= 0.0f && p <= edgeProjection[0]) {
            m_kIntrPt = *secondVertices[0] + *m_rkV1 * m_fIntrTime +
                       firstEdge * (p / edgeProjection[0]);
            return;
        }
    } else if (edgeProjection[0] < -NiTriIntersect_ms_fEpsilon) {
        float p = d.dot(m_kM);
        if (edgeProjection[0] <= p && p <= 0.0f) {
            m_kIntrPt = *secondVertices[0] + *m_rkV1 * m_fIntrTime +
                       firstEdge * (p / edgeProjection[0]);
            return;
        }
    }
    if (edgeProjection[1] > NiTriIntersect_ms_fEpsilon) {
        float p = d.dot(m_kM);
        if (p >= 0.0f && p <= edgeProjection[1]) {
            m_kIntrPt = *secondVertices[0] + *m_rkV1 * m_fIntrTime +
                       secondEdge * (p / edgeProjection[1]);
            return;
        }
    } else if (edgeProjection[1] < -NiTriIntersect_ms_fEpsilon) {
        float p = d.dot(m_kM);
        if (edgeProjection[1] <= p && p <= 0.0f) {
            m_kIntrPt = *secondVertices[0] + *m_rkV1 * m_fIntrTime +
                       secondEdge * (p / edgeProjection[1]);
            return;
        }
    }
    m_kIntrPt = *secondVertices[0] + *m_rkV1 * m_fIntrTime;
}
}   // namespace ns_NiTriIntersect_PEdgeQFaceIntersect

// @f4 0x141bfa050  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1380
namespace ns_NiTriIntersect_PFaceQEdgeIntersect {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    NiPoint3 &operator=(const NiPoint3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &b) const {
        NiPoint3 v;
        v.x = x + b.x;
        v.y = y + b.y;
        v.z = z + b.z;
        return v;
    }
    NiPoint3 operator-(const NiPoint3 &b) const {
        NiPoint3 v;
        v.x = x - b.x;
        v.y = y - b.y;
        v.z = z - b.z;
        return v;
    }
    NiPoint3 operator*(float s) const {
        NiPoint3 v;
        v.x = x * s;
        v.y = y * s;
        v.z = z * s;
        return v;
    }
    NiPoint3 cross(const NiPoint3 &b) const {
        return NiPoint3(y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x);
    }
    float dot(const NiPoint3 &b) const { return x * b.x + y * b.y + z * b.z; }
};

struct NiTriIntersect {
    const NiPoint3 *firstVertices[3], *firstVelocity, *secondVertices[3], *secondVelocity;
    NiPoint3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    NiPoint3 edgeAxes[4];
    float axisProjections[6][3];
    NiPoint3 firstEdge, secondEdge, normal, sideAxes[3];
    float normalSquared, faceProjections[20];
    NiPoint3 otherEdges[2], separatingAxis, otherSideAxes[3];
    float otherNormalSquared, edgeProjection[2], otherFaceProjections[18];
    int contactSide;
    float intervals[6];
    int vertexIndices[6];
    float duration, time;
    NiPoint3 point;
    void PFaceQEdgeIntersect(const NiPoint3 &start, const NiPoint3 &end);
};

extern float NiTriIntersect_ms_fEpsilon;

void NiTriIntersect::PFaceQEdgeIntersect(const NiPoint3 &rkQ0, const NiPoint3 &rkQ1) {
    NiPoint3 relativeOffset = relativeVelocity * time - *firstVertices[0];
    NiPoint3 startOffset = rkQ0 + relativeOffset;
    float u = -normal.dot(secondEdge.cross(startOffset));
    if (u >= 0.0f) {
        float v = normal.dot(firstEdge.cross(startOffset));
        if (v >= 0.0f && u + v <= normalSquared) {
            point = rkQ0 + *secondVelocity * time;
            return;
        }
    }
    NiPoint3 endOffset = rkQ1 + relativeOffset;
    u = -normal.dot(secondEdge.cross(endOffset));
    if (u >= 0.0f) {
        float v = normal.dot(firstEdge.cross(endOffset));
        if (v >= 0.0f && u + v <= normalSquared) {
            point = rkQ1 + *secondVelocity * time;
            return;
        }
    }
    if (edgeProjection[0] > NiTriIntersect_ms_fEpsilon) {
        float p = startOffset.dot(separatingAxis);
        if (p >= 0.0f && p <= edgeProjection[0]) {
            point = *firstVertices[0] + *firstVelocity * time +
                       firstEdge * (p / edgeProjection[0]);
            return;
        }
    } else if (edgeProjection[0] < -NiTriIntersect_ms_fEpsilon) {
        float p = startOffset.dot(separatingAxis);
        if (edgeProjection[0] <= p && p <= 0.0f) {
            point = *firstVertices[0] + *firstVelocity * time +
                       firstEdge * (p / edgeProjection[0]);
            return;
        }
    }
    if (edgeProjection[1] > NiTriIntersect_ms_fEpsilon) {
        float p = startOffset.dot(separatingAxis);
        if (p >= 0.0f && p <= edgeProjection[1]) {
            point = *firstVertices[0] + *firstVelocity * time +
                       secondEdge * (p / edgeProjection[1]);
            return;
        }
    } else if (edgeProjection[1] < -NiTriIntersect_ms_fEpsilon) {
        float p = startOffset.dot(separatingAxis);
        if (edgeProjection[1] <= p && p <= 0.0f) {
            point = *firstVertices[0] + *firstVelocity * time +
                       secondEdge * (p / edgeProjection[1]);
            return;
        }
    }
    point = *firstVertices[0] + *firstVelocity * time;
}
}   // namespace ns_NiTriIntersect_PFaceQEdgeIntersect

// @f4 0x141bfa690  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1474
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("ms_fEpsilon")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: Gamebryo 2.6 CoreLibs/NiMain/Win32/NiMath.inl (NiAbs)
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiTriIntersect.cpp:20 (ms_fEpsilon = 1e-05f, at 0x14384a150 .rdata)
extern const float NiTriIntersect_ms_fEpsilon;
#define ms_fEpsilon NiTriIntersect_ms_fEpsilon

// src: PC_PDB_2019 layout (size 0x260); Gamebryo 2.6 NiTriIntersect.h
class NiTriIntersect
{
protected:
    void PFaceQFaceIntersect();

public:
    const NiPoint3* m_apkP[3];   // 0x0
    const NiPoint3& m_rkV0;   // 0x18
    const NiPoint3* m_apkQ[3];   // 0x20
    const NiPoint3& m_rkV1;   // 0x38
    NiPoint3 m_kD;   // 0x40
    NiPoint3 m_kW;   // 0x4c
    NiPoint3 m_kNxM;   // 0x58
    float m_fNxMdNxM;   // 0x64
    NiPoint3 m_kE0xF0;   // 0x68
    NiPoint3 m_kE0xF1;   // 0x74
    NiPoint3 m_kE1xF0;   // 0x80
    NiPoint3 m_kE1xF1;   // 0x8c
    float m_fE0xF0dD;   // 0x98
    float m_fE0xF1dD;   // 0x9c
    float m_fE0xF2dD;   // 0xa0
    float m_fE1xF0dD;   // 0xa4
    float m_fE1xF1dD;   // 0xa8
    float m_fE1xF2dD;   // 0xac
    float m_fE2xF0dD;   // 0xb0
    float m_fE2xF1dD;   // 0xb4
    float m_fE2xF2dD;   // 0xb8
    float m_fE0xF0dW;   // 0xbc
    float m_fE0xF1dW;   // 0xc0
    float m_fE0xF2dW;   // 0xc4
    float m_fE1xF0dW;   // 0xc8
    float m_fE1xF1dW;   // 0xcc
    float m_fE1xF2dW;   // 0xd0
    float m_fE2xF0dW;   // 0xd4
    float m_fE2xF1dW;   // 0xd8
    float m_fE2xF2dW;   // 0xdc
    NiPoint3 m_kE0;   // 0xe0
    NiPoint3 m_kE1;   // 0xec
    NiPoint3 m_kN;   // 0xf8
    NiPoint3 m_kNxE0;   // 0x104
    NiPoint3 m_kNxE1;   // 0x110
    NiPoint3 m_kNxE2;   // 0x11c
    float m_fNdN;   // 0x128
    float m_fNdF0;   // 0x12c
    float m_fNdF1;   // 0x130
    float m_fNdF2;   // 0x134
    float m_fNdD;   // 0x138
    float m_fNdW;   // 0x13c
    float m_fNxE0dD;   // 0x140
    float m_fNxE1dD;   // 0x144
    float m_fNxE2dD;   // 0x148
    float m_fNxE0dW;   // 0x14c
    float m_fNxE1dW;   // 0x150
    float m_fNxE2dW;   // 0x154
    float m_fNxE0dF0;   // 0x158
    float m_fNxE0dF1;   // 0x15c
    float m_fNxE0dF2;   // 0x160
    float m_fNxE1dF0;   // 0x164
    float m_fNxE1dF1;   // 0x168
    float m_fNxE1dF2;   // 0x16c
    float m_fNxE2dF0;   // 0x170
    float m_fNxE2dF1;   // 0x174
    float m_fNxE2dF2;   // 0x178
    NiPoint3 m_kF0;   // 0x17c
    NiPoint3 m_kF1;   // 0x188
    NiPoint3 m_kM;   // 0x194
    NiPoint3 m_kMxF0;   // 0x1a0
    NiPoint3 m_kMxF1;   // 0x1ac
    NiPoint3 m_kMxF2;   // 0x1b8
    float m_fMdM;   // 0x1c4
    float m_fMdE0;   // 0x1c8
    float m_fMdE1;   // 0x1cc
    float m_fMdE2;   // 0x1d0
    float m_fMdD;   // 0x1d4
    float m_fMdW;   // 0x1d8
    float m_fMxF0dD;   // 0x1dc
    float m_fMxF1dD;   // 0x1e0
    float m_fMxF2dD;   // 0x1e4
    float m_fMxF0dW;   // 0x1e8
    float m_fMxF1dW;   // 0x1ec
    float m_fMxF2dW;   // 0x1f0
    float m_fMxF0dE0;   // 0x1f4
    float m_fMxF0dE1;   // 0x1f8
    float m_fMxF0dE2;   // 0x1fc
    float m_fMxF1dE0;   // 0x200
    float m_fMxF1dE1;   // 0x204
    float m_fMxF1dE2;   // 0x208
    float m_fMxF2dE0;   // 0x20c
    float m_fMxF2dE1;   // 0x210
    float m_fMxF2dE2;   // 0x214
    unsigned int m_uiAxis;   // 0x218
    float m_afPSort[3];   // 0x21c
    float m_afQSort[3];   // 0x228
    int m_aiPIndex[3];   // 0x234
    int m_aiQIndex[3];   // 0x240
    float m_fTime;   // 0x24c
    float m_fIntrTime;   // 0x250
    NiPoint3 m_kIntrPt;   // 0x254
};

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiTriIntersect.cpp:1435 PFaceQFaceIntersect; PC_PDB_2019 0x141bfa690
void NiTriIntersect::PFaceQFaceIntersect()
{
    // Q+T*W = Q0+T*W+u*F0+v*F1 = P0+r*E0+s*E1
    // |N|^2 r = -([N,E1,D]+T*[N,E1,W]+u*[N,E1,F0]+v*[N,E1,F1])
    //         = a0 + b00*u + b01*v
    // |N|^2 s = +([N,E0,D]+T*[N,E0,W]+u*[N,E0,F0]+v*[N,E0,F1])
    //         = a1 + b10*u + b11*v

    float fR, fS;

    // test (u,v) = (0,0);  Q0 inside P-triangle
    float fA0 = -(m_fNxE1dD + m_fIntrTime*m_fNxE1dW);
    float fA1 = m_fNxE0dD + m_fIntrTime*m_fNxE0dW;
    fR = fA0;
    fS = fA1;
    if ( fR >= 0.0f )
    {
        fS = fA1;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            // Q14: vector * scalar operand order uses NiPoint3::operator*(float) which constructs NiPoint3(x,y,z) as Gamebryo 2.6 NiPoint3.inl does.
            m_kIntrPt = (*m_apkQ[0]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    // test (u,v) = (1,0); Q1 inside P-triangle
    float fB00 = -m_fNxE1dF0;
    float fB10 = +m_fNxE0dF0;
    fR = fA0 + fB00;
    if ( fR >= 0.0f )
    {
        fS = fA1 + fB10;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            m_kIntrPt = (*m_apkQ[1]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    // test (u,v) = (0,1); Q2 inside P-triangle
    float fB01 = -m_fNxE1dF1;
    float fB11 = +m_fNxE0dF1;
    fR = fA0 + fB01;
    if ( fR >= 0.0f )
    {
        fS = fA1 + fB11;
        if ( fS >= 0.0f && fR + fS <= m_fNdN )
        {
            m_kIntrPt = (*m_apkQ[2]) + m_rkV1*m_fIntrTime;
            return;
        }
    }

    float fDet, fBound;

    // test v=0, s=0; <Q0,Q1> against <P0,P1>
    if ( fB10 > 0.0f )
    {
        fDet = fB10*fA0 - fB00*fA1;
        if ( fDet >= 0.0f )
        {
            fBound = fB10*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB10 < 0.0f )
    {
        fDet = fB10*fA0 - fB00*fA1;
        if ( fDet <= 0.0f )
        {
            fBound = fB10*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1) <= ms_fEpsilon )
    {
        if ( fB00 > 0.0f )
        {
            fR = ( fA0 >= 0.0f ? fA0 : fA0 + fB00 );
        }
        else if ( fB00 < 0.0f )
        {
            fR = ( fA0 <= m_fNdN ? fA0: fA0 + fB00 );
        }
        else
        {
            fR = fA0;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
        return;
    }

    // test v=0, r=0; <Q0,Q1> against <P0,P2>
    if ( fB00 > 0.0f )
    {
        fDet = fB00*fA1 - fB10*fA0;
        if ( fDet >= 0.0f )
        {
            fBound = fB00*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB00 < 0.0f )
    {
        fDet = fB00*fA1 - fB10*fA0;
        if ( fDet <= 0.0f )
        {
            fBound = fB00*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0) <= ms_fEpsilon )
    {
        if ( fB10 > 0.0f )
        {
            fS = ( fA1 >= 0.0f ? fA1 : fA1 + fB10 );
        }
        else if ( fB10 < 0.0f )
        {
            fS = ( fA1 <= m_fNdN ? fA1 : fA1 + fB10 );
        }
        else
        {
            fS = fA1;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    // test u=0, s=0; <Q0,Q2> against <P0,P1>
    if ( fB11 > 0.0f )
    {
        fDet = fB11*fA0 - fB01*fA1;
        if ( fDet >= 0.0f )
        {
            fBound = fB11*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB11 < 0.0f )
    {
        fDet = fB11*fA0 - fB01*fA1;
        if ( fDet <= 0.0f )
        {
            fBound = fB11*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1) <= ms_fEpsilon )
    {
        if ( fB01 > 0.0f )
        {
            fR = ( fA0 >= 0.0f ? fA0 : fA0 + fB01 );
        }
        else if ( fB01 < 0.0f )
        {
            fR = ( fA0 <= m_fNdN ? fA0 : fA0 + fB01 );
        }
        else
        {
            fR = fA0;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
        return;
    }

    // test u=0, r=0; <Q0,Q2> against <P0,P2>
    if ( fB01 > 0.0f )
    {
        fDet = fB01*fA1 - fB11*fA0;
        if ( fDet >= 0.0f )
        {
            fBound = fB01*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB01 < 0.0f )
    {
        fDet = fB01*fA1 - fB11*fA0;
        if ( fDet <= 0.0f )
        {
            fBound = fB01*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0) <= ms_fEpsilon )
    {
        if ( fB11 > 0.0f )
        {
            fS = ( fA1 >= 0.0f ? fA1 : fA1 + fB11 );
        }
        else if ( fB11 < 0.0f )
        {
            fS = ( fA1 <= m_fNdN ? fA1 : fA1 + fB11 );
        }
        else
        {
            fS = fA1;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    float fB00mB01 = fB00 - fB01;
    float fB10mB11 = fB10 - fB11;
    float fA0pB01 = fA0 + fB01;
    float fA1pB11 = fA1 + fB11;

    // test u+v=1, s=0; <Q1,Q2> against <P0,P1>
    if ( fB10mB11 > 0.0f )
    {
        fDet = fB10mB11*fA0pB01 - fB00mB01*fA1pB11;
        if ( fDet >= 0.0f )
        {
            fBound = fB10mB11*m_fNdN;
            if ( fDet <= fBound )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB10mB11 < 0.0f )
    {
        fDet = fB10mB11*fA0pB01 - fB00mB01*fA1pB11;
        if ( fDet <= 0.0f )
        {
            fBound = fB10mB11*m_fNdN;
            if ( fBound <= fDet )
            {
                fR = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA1pB11) <= ms_fEpsilon )
    {
        if ( fB00mB01 > 0.0f )
        {
            fR = ( fA0pB01 >= 0.0f ? fA0pB01 : fA0pB01 + fB00mB01 );
        }
        else if ( fB00mB01 < 0.0f )
        {
            fR = ( fA0pB01 <= m_fNdN ? fA0pB01 : fA0pB01 + fB00mB01 );
        }
        else
        {
            fR = fA0pB01;
        }

        fR /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fR + m_rkV0*m_fIntrTime;
    }

    // test u+v=1, r=0; <Q1,Q2> against <P0,P2>
    if ( fB00mB01 > 0.0f )
    {
        fDet = fB00mB01*fA1pB11 - fB10mB11*fA0pB01;
        if ( fDet >= 0.0f )
        {
            fBound = fB00mB01*m_fNdN;
            if ( fDet <= fBound )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( fB00mB01 < 0.0f )
    {
        fDet = fB00mB01*fA1pB11 - fB10mB11*fA0pB01;
        if ( fDet <= 0.0f )
        {
            fBound = fB00mB01*m_fNdN;
            if ( fBound <= fDet )
            {
                fS = fDet/fBound;
                m_kIntrPt = (*m_apkP[0]) + m_kE1*fS + m_rkV0*m_fIntrTime;
                return;
            }
        }
    }
    else if ( NiAbs(fA0pB01) <= ms_fEpsilon )
    {
        if ( fB10mB11 > 0.0f )
        {
            fS = ( fA1pB11 >= 0.0f ? fA1pB11 : fA1pB11 + fB10mB11 );
        }
        else if ( fB10mB11 < 0.0f )
        {
            fS = ( fA1pB11 <= m_fNdN ? fA1pB11 : fA1pB11 + fB10mB11 );
        }
        else
        {
            fS = fA1pB11;
        }

        fS /= m_fNdN;
        m_kIntrPt = (*m_apkP[0]) + m_kE0*fS + m_rkV0*m_fIntrTime;
        return;
    }

    // p-triangle contained in q-triangle
    m_kIntrPt = (*m_apkP[0]) + m_rkV0*m_fIntrTime;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("ms_fEpsilon")

// @f4 0x141bfb0c0  gamebryo/corelibs/nicollision/NiTriIntersect.cpp:1831
namespace ns_NiTriIntersect_LocateIntersection {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator+(const NiPoint3 &v) const {
        NiPoint3 p(x + v.x, y + v.y, z + v.z);
        return p;
    }
    NiPoint3 operator*(float scale) const {
        NiPoint3 p(x * scale, y * scale, z * scale);
        return p;
    }
    NiPoint3 operator/(float scale) const { return *this * (1.0f / scale); }
    float squaredLength() const { return x * x + y * y + z * z; }
};

struct MovingTriangle {
    const NiPoint3 *vertex[3];
    const NiPoint3 *velocity;
    NiPoint3 center() const {
        return (*vertex[0] + *vertex[1] + *vertex[2]) / 3.0f;
    }
    NiPoint3 atTime(int index, float time) const {
        return *vertex[index] + *velocity * time;
    }
};
struct TriangleAxes {
    NiPoint3 normal;
    NiPoint3 edges[3];
    float normalSquared;
};
struct NiTriIntersect {
    MovingTriangle first, second;
    char separatingAxes[0xf8 - 0x40];
    TriangleAxes m_kN;
    char firstProjections[0x194 - 0x12c];
    TriangleAxes m_kM;
    char secondProjections[0x218 - 0x1c8];
    int m_uiAxis;
    float firstProjection[3], secondProjection[3];
    int firstVertex[3], secondVertex[3];
    int m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;
    void LocateIntersection();
};
extern void NiTriIntersect_PEdgeQEdgeIntersect(NiTriIntersect *, const NiPoint3 *, const NiPoint3 *, const NiPoint3 *, const NiPoint3 *);
extern void NiTriIntersect_PEdgeQFaceIntersect(NiTriIntersect *, const NiPoint3 *, const NiPoint3 *);
extern void NiTriIntersect_PFaceQEdgeIntersect(NiTriIntersect *, const NiPoint3 *, const NiPoint3 *);
extern void NiTriIntersect_PFaceQFaceIntersect(NiTriIntersect *);

void NiTriIntersect::LocateIntersection() {
    if (!m_uiAxis) {
        m_kN.normalSquared = m_kN.normal.squaredLength();
        m_kM.normalSquared = m_kM.normal.squaredLength();
        if (m_kN.normalSquared <= m_kM.normalSquared)
            m_kIntrPt = first.center();
        else
            m_kIntrPt = second.center();
    } else if (secondProjection[0] > firstProjection[2]) {
        if (firstProjection[1] < firstProjection[2])
            m_kIntrPt = first.atTime(firstVertex[2], m_fIntrTime);
        else if (firstProjection[0] < firstProjection[1]) {
            if (secondProjection[0] < secondProjection[1])
                m_kIntrPt = second.atTime(secondVertex[0], m_fIntrTime);
            else if (secondProjection[1] < secondProjection[2])
                NiTriIntersect_PEdgeQEdgeIntersect(this, first.vertex[firstVertex[1]], first.vertex[firstVertex[2]],
                              second.vertex[secondVertex[0]], second.vertex[secondVertex[1]]);
            else
                NiTriIntersect_PEdgeQFaceIntersect(this, first.vertex[firstVertex[1]], first.vertex[firstVertex[2]]);
        } else if (secondProjection[0] < secondProjection[1])
            m_kIntrPt = second.atTime(secondVertex[0], m_fIntrTime);
        else if (secondProjection[1] < secondProjection[2])
            NiTriIntersect_PFaceQEdgeIntersect(this, second.vertex[secondVertex[0]], second.vertex[secondVertex[1]]);
        else
            NiTriIntersect_PFaceQFaceIntersect(this);
    } else if (secondProjection[2] < firstProjection[0]) {
        if (firstProjection[0] < firstProjection[1])
            m_kIntrPt = first.atTime(firstVertex[0], m_fIntrTime);
        else if (firstProjection[1] < firstProjection[2]) {
            if (secondProjection[1] < secondProjection[2])
                m_kIntrPt = second.atTime(secondVertex[2], m_fIntrTime);
            else if (secondProjection[0] < secondProjection[1])
                NiTriIntersect_PEdgeQEdgeIntersect(this, first.vertex[firstVertex[0]], first.vertex[firstVertex[1]],
                              second.vertex[secondVertex[1]], second.vertex[secondVertex[2]]);
            else
                NiTriIntersect_PEdgeQFaceIntersect(this, first.vertex[firstVertex[0]], first.vertex[firstVertex[1]]);
        } else if (secondProjection[1] < secondProjection[2])
            m_kIntrPt = second.atTime(secondVertex[2], m_fIntrTime);
        else if (secondProjection[0] < secondProjection[1])
            NiTriIntersect_PFaceQEdgeIntersect(this, second.vertex[secondVertex[1]], second.vertex[secondVertex[2]]);
        else
            NiTriIntersect_PFaceQFaceIntersect(this);
    }
}
}   // namespace ns_NiTriIntersect_LocateIntersection
