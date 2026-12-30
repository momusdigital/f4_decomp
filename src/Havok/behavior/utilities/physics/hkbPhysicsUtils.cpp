// Functions of Havok/behavior/utilities/physics/hkbPhysicsUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include "hkbContext.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418a98f0  Havok/behavior/utilities/physics/hkbPhysicsUtils.cpp:191
namespace ns_hkbPhysicsUtils_computeRadialComVelocity {
class hkbGenerator;


namespace hkMath {
    // src: Havok SDK (hkMath::sqrt, SSE path)
    __forceinline float sqrt(const float r)
    {
        const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
        return _mm_cvtss_f32(s);
    }
}

// src: PC_PDB_2019 0x1418a98f0
class hkbPhysicsUtils {
public:
    static void computeComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, hkVector4f& comVelOut);
    static void computeRadialComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, int xAxisMS, int yAxisMS, float& angle, float& radialSpeed);
};

void hkbPhysicsUtils::computeRadialComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, int xAxisMS, int yAxisMS, float& angle, float& radialSpeed)
{
    hkVector4f comVel;
    computeComVelocity(generator, context, time, deltaTimeForFiniteDifference, comVel);

    float x = comVel(xAxisMS);
    float y = comVel(yAxisMS);
    float lengthSquared = x * x + y * y;
    if (lengthSquared < 1e-5f) {
        angle = 0.0f;
        radialSpeed = 0.0f;
    } else {
        float length = hkMath::sqrt(lengthSquared);
        float invLength = 1.0f / length;
        radialSpeed = length;
        angle = atan2f(y * invLength, x * invLength);
    }
}
}   // namespace ns_hkbPhysicsUtils_computeRadialComVelocity
