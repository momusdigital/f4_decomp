// Functions of gamebryo/corelibs/nianimation/NiBezPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/NiAnimationKey.h"
#include "types/NiPosKey.h"

// @f4 0x141c4bf10  gamebryo/corelibs/nianimation/NiBezPosKey.cpp:125
namespace ns_NiBezPosKey_ComputeMaxCurvature {
struct CurveVector {
    float x, y, z;
    CurveVector() {}
    CurveVector& operator=(const CurveVector& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    CurveVector(float x, float y, float z) : x(x), y(y), z(z) {}
    CurveVector operator+(const CurveVector& v) const {
        return CurveVector(x + v.x, y + v.y, z + v.z);
    }
    CurveVector operator*(float scale) const {
        return CurveVector(x * scale, y * scale, z * scale);
    }
    CurveVector cross(const CurveVector& v) const {
        return CurveVector(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float lengthSquared() const { return x * x + y * y + z * z; }
};

struct BezierPositionKey {
    static void firstDerivative(float t, const BezierPositionKey& key, const BezierPositionKey&, CurveVector& out) {
        out = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
    }
    static void secondDerivative(float t, const BezierPositionKey& key, const BezierPositionKey&, CurveVector& out) {
        out = key.quadratic * 2.0f + key.cubic * (6.0f * t);
    }
    float time;
    CurveVector value, incoming, outgoing, quadratic, cubic;
};

extern int NiPosKey_ms_iSampleSize;
extern float NiPosKey_ms_fSampleDelta;

// src: reasoned from the angular rate of the tangent sampled across cubic position keys.
float MaxBezierTangentRate(const BezierPositionKey* pkKeys, unsigned uiNumKeys) {
    float maximum = 0.0f;
    for (unsigned segment = 0; segment < uiNumKeys - 1; ++segment) {
        const BezierPositionKey& key = pkKeys[segment];
        for (int sample = 0; sample <= NiPosKey_ms_iSampleSize; ++sample) {
            float t = float(sample) * NiPosKey_ms_fSampleDelta;
            CurveVector velocity, acceleration;
            BezierPositionKey::firstDerivative(t, key, pkKeys[segment + 1], velocity);
            BezierPositionKey::secondDerivative(t, key, pkKeys[segment + 1], acceleration);
            float rate = sqrtf(velocity.cross(acceleration).lengthSquared()) / velocity.lengthSquared();
            if (rate > maximum)
                maximum = rate;
        }
    }
    return maximum;
}
}   // namespace ns_NiBezPosKey_ComputeMaxCurvature

// @f4 0x141c4c2e0  gamebryo/corelibs/nianimation/NiBezPosKey.cpp:38
namespace ns_NiBezPosKey_Equal {
// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3 &pnt) const
    {
        return x == pnt.x && y == pnt.y && z == pnt.z;
    }
};



struct NiBezPosKey : NiPosKey
{
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

bool NiPosKey_Equal(const NiPosKey *key0, const NiPosKey *key1);

// NiBezPosKey::Equal  // src: PDB 1.10.155
bool NiBezPosKey_Equal(const NiBezPosKey *key0, const NiBezPosKey *key1)
{
    bool result = NiPosKey_Equal(key0, key1);
    if (!result)
        return result;
    return key0->m_InTan == key1->m_InTan && key0->m_OutTan == key1->m_OutTan;
}
}   // namespace ns_NiBezPosKey_Equal
