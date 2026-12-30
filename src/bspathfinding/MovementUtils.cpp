// Functions of bspathfinding/MovementUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <float.h>
#include "NiMatrix3.h"

// @f4 0x1424e9a20  bspathfinding/MovementUtils.cpp:37
namespace ns_MovementUtils_ComputeRotationFromDelta {
// MovementUtils_ComputeRotationFromDelta: 152 bytes.
// Real name (PC_PDB_2019): MovementUtils::ComputeRotationFromDelta
// Declaration: float MovementUtils::ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
// Decorated: ?ComputeRotationFromDelta@MovementUtils@@YAMMMM@Z
// Original source file: BSPathfinding/MovementUtils.cpp
// Tag it: // src: PC_PDB_2019 0x1424e9a20
// Read it with `python3 f4check.py --disasm 0x1424e9a20` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace MovementUtils {

// src: PC_PDB_2019 0x1424e9a20
// Turn speed needed to go from the current angle to the target angle (wrapped to [-PI, PI]) within afTimeDelta.
float ComputeRotationFromDelta(float afCurrentAngle, float afTargetAngle, float afTimeDelta)
{
    if (afTimeDelta > 0.0f) {
        float fDelta = afTargetAngle - afCurrentAngle;
        if (fDelta > 3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) - 3.1415927f;
        } else if (fDelta < -3.1415927f) {
            fDelta = fmodf(fDelta - -3.1415927f, 6.2831855f) + 3.1415927f;
        }
        return fDelta / afTimeDelta;
    }
    return 0.0f;
}

}  // namespace MovementUtils
}   // namespace ns_MovementUtils_ComputeRotationFromDelta

// @f4 0x1424e9fc0  bspathfinding/MovementUtils.cpp:151
// Returns the elevation angle of a direction: atan2 of its z against the length of its x/y part.
float MovementUtils_ComputePitchFromVector(const float* direction)
{
    return atan2f(direction[2], sqrtf(direction[0] * direction[0] + direction[1] * direction[1]));
}

// @f4 0x1424e9ff0  bspathfinding/MovementUtils.cpp:160
namespace ns_MovementUtils_ComputeHeadingOffsetBetweenVectors {
extern "C" float atan2f_2(float y, float x);
extern "C" float real_c0490fdb;
extern "C" float real_40c90fdb;
extern "C" float real_40490fdb;
extern "C" float real_c0c90fdb;


extern "C" float MovementUtils_ComputeHeadingOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo)
{
    float angle = atan2f_2(aVectorTo.x, aVectorTo.y);
    float result = angle - atan2f_2(aVectorFrom.x, aVectorFrom.y);
    if (result < real_c0490fdb) {
        result += real_40c90fdb;
    }
    if (result > real_40490fdb) {
        result += real_c0c90fdb;
    }
    return result;
}
}   // namespace ns_MovementUtils_ComputeHeadingOffsetBetweenVectors

// @f4 0x1424ea060  bspathfinding/MovementUtils.cpp:174
namespace ns_MovementUtils_ComputePitchOffsetBetweenVectors {
extern const float real_c0490fdb;
extern const float real_40c90fdb;
extern const float real_40490fdb;
extern const float real_c0c90fdb;

namespace MovementUtils
{
float ComputePitchOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo);

// src: PC_PDB_2019 0x1424ea060
float ComputePitchOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo)
{
    float toPitch = atan2f(aVectorTo.z, sqrtf(aVectorTo.x * aVectorTo.x + aVectorTo.y * aVectorTo.y));
    float fromPitch = atan2f(aVectorFrom.z, sqrtf(aVectorFrom.x * aVectorFrom.x + aVectorFrom.y * aVectorFrom.y));
    float diff = toPitch - fromPitch;
    if (diff < real_c0490fdb)
        diff += real_40c90fdb;
    if (diff > real_40490fdb)
        diff += real_c0c90fdb;
    return diff;
}
}
}   // namespace ns_MovementUtils_ComputePitchOffsetBetweenVectors

// @f4 0x1424ea110  bspathfinding/MovementUtils.cpp:188
namespace ns_MovementUtils_ComputeAngleBetweenVectors {
namespace MovementUtils
{
    float ComputeAngleBetweenVectors(const NiPoint3& aVector1, const NiPoint3& aVector2)
    {
        float fDot = aVector1.x * aVector2.x + aVector1.y * aVector2.y + aVector1.z * aVector2.z;
        if (fDot > -1.0f)
        {
            if (fDot < 1.0f)
                return acosf(fDot);
            return 0.0f;
        }
        return 3.14159265f;
    }
}
}   // namespace ns_MovementUtils_ComputeAngleBetweenVectors

// @f4 0x1424ea180  bspathfinding/MovementUtils.cpp:211
namespace ns_MovementUtils_ComputeCurrentSpeedForNormalizedDirection_float {
namespace Movement {
// src: PC_PDB_2019 0x1424ea180
struct MaxSpeeds {
    float Speeds[7][4];
};
}

extern const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;
extern const float real_40000000;
extern const float real_3f800000;

// src: reasoned name for the absolute directional component
static inline float DirectionMagnitude(float component)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(component), xmm_7fffffff7fffffff7fffffff7fffffff));
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424ea180
float ComputeCurrentSpeedForNormalizedDirection(
    const NiPoint3& arSpeedVector, const Movement::MaxSpeeds& arCurrentMaxSpeeds,
    float& arRetMinSpeed, float& arRetMaxSpeed)
{
    const float lengthSquared = arSpeedVector.x * arSpeedVector.x +
                                arSpeedVector.y * arSpeedVector.y +
                                arSpeedVector.z * arSpeedVector.z;
    float length = sqrtf(lengthSquared);
    float result = 0.0f;
    if (length > 0.0f) {
        float inverseLength = real_3f800000 / length;
        float x = arSpeedVector.x * inverseLength;
        float y = arSpeedVector.y * inverseLength;
        float walkWeight, runWeight;
        if (length >= real_40000000) {
            walkWeight = 0.0f;
            runWeight = real_3f800000;
        } else if (!(length > real_3f800000)) {
            walkWeight = length;
            runWeight = 0.0f;
        } else {
            runWeight = length - real_3f800000;
            walkWeight = real_3f800000 - runWeight;
        }
        int xDirection = (x >= 0.0f) ? 1 : 0;
        int yDirectionOffset = (y >= 0.0f) ? 0 : 1;
        float xWeight = DirectionMagnitude(x);
        float yWeight = DirectionMagnitude(y);
        int yDirection = 2 + yDirectionOffset;
        float inverseWeight = real_3f800000 / (yWeight + xWeight);
        result = ((arCurrentMaxSpeeds.Speeds[xDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * xWeight +
                  (arCurrentMaxSpeeds.Speeds[yDirection][1] * walkWeight +
                   runWeight * arCurrentMaxSpeeds.Speeds[yDirection][2]) * yWeight) * inverseWeight;
        arRetMinSpeed = (arCurrentMaxSpeeds.Speeds[xDirection][1] * xWeight +
                         arCurrentMaxSpeeds.Speeds[yDirection][1] * yWeight) * inverseWeight;
        arRetMaxSpeed = (yWeight * arCurrentMaxSpeeds.Speeds[yDirection][2] +
                         xWeight * arCurrentMaxSpeeds.Speeds[xDirection][2]) * inverseWeight;
    } else {
        arRetMinSpeed = arCurrentMaxSpeeds.Speeds[2][1];
        arRetMaxSpeed = arCurrentMaxSpeeds.Speeds[2][2];
    }
    return result;
}
}
}   // namespace ns_MovementUtils_ComputeCurrentSpeedForNormalizedDirection_float

// @f4 0x1424ea320  bspathfinding/MovementUtils.cpp:281
namespace ns_MovementUtils_ComputeCurrentSpeedForDirection {
class NiPoint3 {
public:
    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }

    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-06f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }

    float x;
    float y;
    float z;
};

namespace Movement {
struct MaxSpeeds {
    float Speeds[7][4];
};
}  // namespace Movement

namespace MovementUtils {
float ComputeCurrentSpeedForDirection(const NiPoint3& arUnitVector, float afSpeed,
                                      const Movement::MaxSpeeds& arCurrentMaxSpeeds);

// src: PC_PDB_2019 0x1424ea320
float ComputeCurrentSpeedForDirection(const NiPoint3& arSpeedVector, const Movement::MaxSpeeds& arCurrentMaxSpeeds) {
    NiPoint3 unitVector = arSpeedVector;
    const float fSpeed = unitVector.Unitize();
    return ComputeCurrentSpeedForDirection(unitVector, fSpeed, arCurrentMaxSpeeds);
}
}  // namespace MovementUtils
}   // namespace ns_MovementUtils_ComputeCurrentSpeedForDirection

// @f4 0x1424ea3d0  bspathfinding/MovementUtils.cpp:294
namespace ns_MovementUtils_ComputeCurrentSpeedForDirection_float {
namespace Movement {
struct MaxSpeeds {
  float speeds[7][4];
};
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424ea3d0
float ComputeCurrentSpeedForDirection(const NiPoint3 &arDirectionVector, float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
  float fAbsX = fabsf(arDirectionVector.x);
  float fAbsY = fabsf(arDirectionVector.y);
  if (fAbsX + fAbsY > 0.0f) {
    float fWalk = arCurrentMaxSpeeds.speeds[2][1];
    float fRun = arCurrentMaxSpeeds.speeds[2][2];
    float fNorm;
    if (afSpeedC <= fWalk) {
      if (fWalk > 0.0f)
        fNorm = afSpeedC / fWalk;
      else
        fNorm = 0.0f;
    } else if (afSpeedC >= fRun) {
      if (fRun > 0.0f)
        fNorm = afSpeedC / fRun + 1.0f;
      else
        fNorm = 0.0f;
    } else {
      float fRange = fRun - fWalk;
      if (fRange > 0.0f)
        fNorm = (afSpeedC - fWalk) / fRange + 1.0f;
      else
        fNorm = fWalk;
    }
    int iX = arDirectionVector.x >= 0.0f ? 1 : 0;
    int iY = arDirectionVector.y < 0.0f ? 3 : 2;
    float fSpeedX;
    if (fNorm <= 1.0f)
      fSpeedX = fNorm * arCurrentMaxSpeeds.speeds[iX][1];
    else if (fNorm <= 2.0f)
      fSpeedX = (2.0f - fNorm) * arCurrentMaxSpeeds.speeds[iX][1] + (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iX][2];
    else
      fSpeedX = (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iX][2];
    fSpeedX *= fAbsX;
    float fSpeedY;
    if (fNorm <= 1.0f)
      fSpeedY = fNorm * arCurrentMaxSpeeds.speeds[iY][1];
    else if (fNorm <= 2.0f)
      fSpeedY = (2.0f - fNorm) * arCurrentMaxSpeeds.speeds[iY][1] + (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iY][2];
    else
      fSpeedY = (fNorm - 1.0f) * arCurrentMaxSpeeds.speeds[iY][2];
    fSpeedY *= fAbsY;
    return sqrtf(fSpeedX * fSpeedX + fSpeedY * fSpeedY);
  }
  return 0.0f;
}
}
}   // namespace ns_MovementUtils_ComputeCurrentSpeedForDirection_float

// @f4 0x1424ea5d0  bspathfinding/MovementUtils.cpp:355
namespace ns_MovementUtils_CanReachGoalAtCurrentSpeed {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator-(const NiPoint3 &v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator+(const NiPoint3 &v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float Dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
    float SqrLength() const { return Dot(*this); }
};
struct MovementBand {
    float idle, walk, run, sprint;
};
struct MovementRates {
    MovementBand directions[6];
    MovementBand turning;
};
extern float fSmallAngleSpeedS_MovementUtils;
extern float TWOPI_MovementUtils;
extern const NiPoint3 NiPoint3_UNIT_Z;

// src: reasoned from the planar destination test and speed-dependent turning circle.
bool CanReachDestinationByTurning(const NiPoint3 &arLocationC, const NiPoint3 &arGoalC, float afHeadingC,
                                  float afSpeedC, const MovementRates &arCurrentMaxSpeedsC) {
    NiPoint3 forward(sinf(afHeadingC), cosf(afHeadingC), 0.0f);
    float lateral = (arGoalC - arLocationC).Cross(forward).z;
    bool reachable = true;
    if (fabsf(lateral) > 0.1f) {
        const MovementBand &ratesForward = arCurrentMaxSpeedsC.directions[2];
        float gait;
        float walk = ratesForward.walk;
        float run = ratesForward.run;
        if (afSpeedC <= walk) {
            gait = walk > 0.0f ? afSpeedC / walk : 0.0f;
        } else if (afSpeedC >= run) {
            gait = run > 0.0f ? 1.0f + afSpeedC / run : 0.0f;
        } else {
            float range = run - walk;
            gait = range > 0.0f ? 1.0f + (afSpeedC - walk) / range : walk;
        }

        float turnRate;
        if (gait <= 1.0f)
            turnRate = arCurrentMaxSpeedsC.turning.walk;
        else if (gait <= 2.0f)
            turnRate = (2.0f - gait) * arCurrentMaxSpeedsC.turning.walk + (gait - 1.0f) * arCurrentMaxSpeedsC.turning.run;
        else
            turnRate = arCurrentMaxSpeedsC.turning.run;

        if (turnRate >= fSmallAngleSpeedS_MovementUtils) {
            const float radiusSquared = (TWOPI_MovementUtils / turnRate) * afSpeedC * 0.318309886f;
            const float radius = sqrtf(radiusSquared);
            float sign = lateral < 0.0f ? -1.0f : 1.0f;
            NiPoint3 offset = forward.Cross(NiPoint3_UNIT_Z) * radius * sign;
            NiPoint3 center = arLocationC + offset;
            NiPoint3 delta(arGoalC.x - center.x, arGoalC.y - center.y, 0.0f);
            reachable = delta.SqrLength() >= radiusSquared;
        } else {
            reachable = false;
        }
    }
    return reachable;
}
}   // namespace ns_MovementUtils_CanReachGoalAtCurrentSpeed

// @f4 0x1424eaa70  bspathfinding/MovementUtils.cpp:443
namespace ns_MovementUtils_EstimateTransitionDistance {
namespace MovementUtils
{
// src: PC_PDB_2019 0x1424eaa70
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
    float afDeceleration, float& arOutDistance, float& arOutTime)
{
    const float delta = afTargetSpeed - afCurrentSpeed;
    const float rate = delta >= 0.0f ? afAcceleration : afDeceleration;
    bool valid = false;
    if (rate > 0.0f)
    {
        const float time = fabsf(delta) / rate;
        const float distance = (afCurrentSpeed + delta * 0.5f) * time;
        arOutTime = time;
        arOutDistance = distance;
        valid = true;
    }
    else
    {
        arOutTime = FLT_MAX;
        arOutDistance = FLT_MAX;
    }
    return valid;
}
}
}   // namespace ns_MovementUtils_EstimateTransitionDistance

// @f4 0x1424eaae0  bspathfinding/MovementUtils.cpp:479
// Solves a constant-acceleration move for its duration and final speed:
//   distance = initialSpeed * t + acceleration * t^2 / 2
// so t = (sqrt(initialSpeed^2 + 2 * acceleration * distance) - initialSpeed)
//     / acceleration, and the final speed is initialSpeed + acceleration * t.
// The move is only solved when the acceleration is at least 5.0 and the
// radicand is not negative.  src: reasoned name (movement module; the
// neighbouring helpers in this unit are the MovementAgent/MovementArbiter
// solvers)
bool SolveAcceleratedMove(float acceleration, float distance, float initialSpeed,
                          float* outDuration, float* outSpeed)
{
    bool solved = acceleration >= 5.0f;
    if (solved) {
        float radicand = 2.0f * acceleration * distance + initialSpeed * initialSpeed;
        solved = radicand >= 0.0f;
        if (solved) {
            float duration = (sqrtf(radicand) - initialSpeed) / acceleration;
            *outDuration = duration;
            *outSpeed = duration * acceleration + initialSpeed;
        }
    }
    return solved;
}

// @f4 0x1424eab50  bspathfinding/MovementUtils.cpp:508
namespace ns_MovementUtils_ComputeSpeedForDistanceAndTargetSpeed {
// src: PC_PDB_2019 0x1424eab50

extern "C" const float real_40a00000;

namespace MovementUtils {

bool ComputeSpeedForDistanceAndTargetSpeed(
    float afAcceleration,
    float afDeceleration,
    float afCurrentSpeed,
    float afTargetSpeed,
    float afDistance,
    float& arfOutTime,
    float& arfOutSpeed,
    bool abValidateAcceleration)
{
    float accel = (afCurrentSpeed > afTargetSpeed) ? -afDeceleration : afAcceleration;
    if (abValidateAcceleration && fabsf(accel) < real_40a00000) {
        return false;
    }

    float disc = (afTargetSpeed * afTargetSpeed) - (accel * 2.0f * afDistance);
    bool valid = (disc >= 0.0f);
    if (valid) {
        float speed = sqrtf(disc);
        arfOutSpeed = speed;
        arfOutTime = (afTargetSpeed - speed) / accel;
    }
    return valid;
}

} // namespace MovementUtils
}   // namespace ns_MovementUtils_ComputeSpeedForDistanceAndTargetSpeed

// @f4 0x1424eabd0  bspathfinding/MovementUtils.cpp:535
namespace ns_MovementUtils_LimitAngularVelocityComponent {
namespace MovementUtils {
float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC, float afAngularDistanceC);
}

// src: PC_PDB_2019 0x1424eabd0
float MovementUtils::LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC, float afAngularDistanceC)
{
    if (afAngularDistanceC > 3.14159274f)
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.14159274f, 6.28318548f) - 3.14159274f;
    else if (afAngularDistanceC < -3.14159274f)
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.14159274f, 6.28318548f) + 3.14159274f;
    float fAbsVelocity = fabsf(afRequestedAngularVelocityC);
    float fLimit = fAbsVelocity;
    float fAbsDistance = fabsf(afAngularDistanceC);
    float fAcceleration = (fAbsVelocity > 0.0f) ? -afMaxAccelerationC : afMaxAccelerationC;
    float fRadicand = fAcceleration * -2.0f * fAbsDistance;
    if (fRadicand >= 0.0f)
        fLimit = sqrtf(fRadicand);
    float fReduction = afFrameDeltaTimeC * 0.5f * afMaxAccelerationC;
    if (fLimit <= fReduction)
        fReduction = 0.0f;
    fLimit -= fReduction;
    float fResult = fAbsVelocity > fLimit ? fLimit : fAbsVelocity;
    if (afRequestedAngularVelocityC < 0.0f)
        fResult = -fResult;
    return fResult;
}
}   // namespace ns_MovementUtils_LimitAngularVelocityComponent

// @f4 0x1424eace0  bspathfinding/MovementUtils.cpp:722
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_MovementUtils_ComputeRotationBetweenDirectionVectors {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMIdentityR3;

static __forceinline void SetRow(NiPoint4& row, const NiPoint3& axis) {
    row.Set(axis.x, axis.y, axis.z, 0.0f);
}

static __forceinline void SetBasis(NiMatrix3& basis, const NiPoint3& right, const NiPoint3& direction,
                                   NiPoint3 normal) {
    SetRow(basis.m_pEntry[0], right);
    SetRow(basis.m_pEntry[1], direction);
    SetRow(basis.m_pEntry[2], normal);
}

static __forceinline __m128 Packed(const NiPoint4& row) { return _mm_load_ps(row.m_pt); }

static __forceinline NiMatrix3 Transposed(const NiMatrix3& input) {
    NiMatrix3 result;
    const NiPoint4* entry = input.m_pEntry;
    __m128 row0 = Packed(entry[0]);
    __m128 row1 = Packed(entry[1]);
    __m128 row2 = Packed(entry[2]);
    __m128 ab = _mm_shuffle_ps(row0, row1, 0x44);
    __m128 highAB = _mm_shuffle_ps(row0, row1, 0xee);
    __m128 cd = _mm_shuffle_ps(row2, DirectX_g_XMIdentityR3, 0x44);
    __m128 highCD = _mm_shuffle_ps(row2, DirectX_g_XMIdentityR3, 0xee);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_shuffle_ps(ab, cd, 0x88));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_shuffle_ps(ab, cd, 0xdd));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_shuffle_ps(highAB, highCD, 0x88));
    return result;
}

static __forceinline __m128 Rotate(const NiMatrix3& matrix, __m128 rightAxis, __m128 v) {
    const NiPoint4* entry = matrix.m_pEntry;
    __m128 x = _mm_mul_ps(rightAxis, _mm_shuffle_ps(v, v, 0));
    __m128 y = _mm_mul_ps(Packed(entry[1]), _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(Packed(entry[2]), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static __forceinline NiPoint4 MakeRow(__m128 v) {
    NiPoint4 row;
    row.v.x = v.m128_f32[0];
    row.v.y = v.m128_f32[1];
    row.v.z = v.m128_f32[2];
    row.v.w = v.m128_f32[3];
    return row;
}

static __forceinline void SetRow(NiPoint4& row, __m128 v) { row = MakeRow(v); }

static __forceinline void MultiplyRow(NiPoint4& dest, const NiPoint4& source, const NiMatrix3& right, __m128 rightAxis) {
    __m128 v = Packed(source);
    SetRow(dest, Rotate(right, rightAxis, v));
}

static __forceinline NiMatrix3 Multiply(const NiMatrix3& left, const NiMatrix3& right) {
    NiMatrix3 result;
    __m128 rightAxis = Packed(right.m_pEntry[0]);

    __m128 v = Packed(left.m_pEntry[0]);
    const NiPoint4* entry = right.m_pEntry;
    const __m128& direction = Packed(entry[1]);
    const __m128& xScale = _mm_shuffle_ps(v, v, 0);
    __m128 x = _mm_mul_ps(rightAxis, xScale);
    __m128 y = _mm_mul_ps(direction, _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(Packed(entry[2]), _mm_shuffle_ps(v, v, 0xaa));
    SetRow(result.m_pEntry[0], _mm_add_ps(_mm_add_ps(x, y), z));

    MultiplyRow(result.m_pEntry[1], left.m_pEntry[1], right, rightAxis);
    MultiplyRow(result.m_pEntry[2], left.m_pEntry[2], right, rightAxis);
    return result;
}

static __forceinline NiPoint3 UnitPerpendicular(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 normal(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    normal.Unitize();
    return normal;
}

static __forceinline void CopyMatrix(NiMatrix3& dest, const NiMatrix3& source) {
    for (int i = 0; i < 3; ++i)
        dest.m_pEntry[i] = source.m_pEntry[i];
}

namespace MovementUtils {
// src: PC_PDB_2019 0x1424eace0
void ComputeRotationBetweenDirectionVectors(const NiPoint3& arFromUnitVec, const NiPoint3& arToUnitVec,
                                            NiMatrix3& arOutRot) {
    NiPoint3 fromRight = UnitPerpendicular(arFromUnitVec, NiPoint3::UNIT_Z);
    NiMatrix3 fromRot;
    SetBasis(fromRot, fromRight, arFromUnitVec, fromRight.Cross(arFromUnitVec));
    NiPoint3 toRight = UnitPerpendicular(arToUnitVec, NiPoint3::UNIT_Z);
    NiMatrix3 toRot;
    SetBasis(toRot, toRight, arToUnitVec, toRight.Cross(arToUnitVec));
    CopyMatrix(arOutRot, Multiply(Transposed(fromRot), toRot));
}
}
}   // namespace ns_MovementUtils_ComputeRotationBetweenDirectionVectors
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1424eb0e0  bspathfinding/MovementUtils.cpp:570
namespace ns_MovementUtils_NormalizeSpeed {
namespace Movement {
    struct MaxSpeeds {
        enum Direction { kForward = 2, kDirectionCount = 7 };
        enum Gait { kWalk = 1, kRun = 2, kGaitCount = 4 };
        float speed[kDirectionCount][kGaitCount];
    };
}

namespace MovementUtils {
    // src: PC_PDB_2019 0x1424eb0e0
    float NormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC)
    {
        const float walkSpeed = arCurrentMaxSpeedsC.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kWalk];
        float runSpeed = arCurrentMaxSpeedsC.speed[Movement::MaxSpeeds::kForward][Movement::MaxSpeeds::kRun];
        float normalizedSpeed;
        if (!(afSpeedC > walkSpeed)) {
            normalizedSpeed = walkSpeed > 0.0f ? afSpeedC / walkSpeed : 0.0f;
        } else if (!(afSpeedC < runSpeed)) {
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + afSpeedC / runSpeed : 0.0f;
        } else {
            runSpeed -= walkSpeed;
            normalizedSpeed = runSpeed > 0.0f ? 1.0f + (afSpeedC - walkSpeed) / runSpeed : walkSpeed;
        }
        return normalizedSpeed;
    }
}
}   // namespace ns_MovementUtils_NormalizeSpeed

// @f4 0x1424eb190  bspathfinding/MovementUtils.cpp:618
namespace ns_MovementUtils_DenormalizeSpeedForDirection {
// src: PC_PDB_2019 0x1424eb190

namespace Movement {
enum SPEED_DIRECTION { SD_LEFT = 0, SD_RIGHT = 1, SD_FORWARD = 2, SD_BACK = 3, SD_ROTATE = 4 };

// The maximum speeds per direction: a 0 entry, walk, run and sprint.
struct MaxSpeeds {
    float afSpeeds[5][4];
};
}

namespace MovementUtils {
float DenormalizeSpeedForDirection(float afSpeedC, const Movement::SPEED_DIRECTION& areDirectionC,
                                   const Movement::MaxSpeeds& arCurrentMaxSpeedsC, bool abSprintingC);
}

// Converts a normalized speed (0..1 walk, 1..2 run) into a real speed for the direction; forward sprints use the
// sprint speed.
float MovementUtils::DenormalizeSpeedForDirection(float afSpeedC, const Movement::SPEED_DIRECTION& areDirectionC,
                                                  const Movement::MaxSpeeds& arCurrentMaxSpeedsC, bool abSprintingC)
{
    if (areDirectionC == Movement::SD_FORWARD && abSprintingC && afSpeedC >= 1.99f)
        return arCurrentMaxSpeedsC.afSpeeds[Movement::SD_FORWARD][3];
    if (afSpeedC <= 1.0f)
        return afSpeedC * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][1];
    if (afSpeedC <= 2.0f)
        return (2.0f - afSpeedC) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][1] +
               (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][2];
    return (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.afSpeeds[areDirectionC][2];
}
}   // namespace ns_MovementUtils_DenormalizeSpeedForDirection

// @f4 0x1424eb210  bspathfinding/MovementUtils.cpp:642
namespace ns_MovementUtils_GetMaxRotationSpeedFromSpeed {
class NiPoint3;
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    void GetMaxRotationSpeedFromNormalizedSpeed(float, const Movement::MaxSpeeds&, NiPoint3&);

    // src: PC_PDB_2019 0x1424eb210
    void GetMaxRotationSpeedFromSpeed(float afSpeedC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC,
        NiPoint3& arOutMaxRotationSpeed)
    {
        GetMaxRotationSpeedFromNormalizedSpeed(NormalizeSpeed(afSpeedC, arCurrentMaxSpeedsC),
            arCurrentMaxSpeedsC, arOutMaxRotationSpeed);
    }
}
}   // namespace ns_MovementUtils_GetMaxRotationSpeedFromSpeed

// @f4 0x1424eb330  bspathfinding/MovementUtils.cpp:686
namespace ns_MovementUtils_NormalizeAngleAcceleration {
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    inline void GetMaxRotationSpeedFromNormalizedSpeed(float normalized, const Movement::MaxSpeeds& speeds, NiPoint3& rotation)
    {
        if (normalized <= 1.0f)
        {
            rotation.x = speeds.Speeds[4][1];
            rotation.y = speeds.Speeds[5][1];
            rotation.z = speeds.Speeds[6][1];
        }
        else if (normalized <= 2.0f)
        {
            const float walk = 2.0f - normalized;
            const float run = normalized - 1.0f;
            rotation.x = walk * speeds.Speeds[4][1] + run * speeds.Speeds[4][2];
            rotation.y = walk * speeds.Speeds[5][1] + run * speeds.Speeds[5][2];
            rotation.z = walk * speeds.Speeds[6][1] + run * speeds.Speeds[6][2];
        }
        else
        {
            rotation.x = speeds.Speeds[4][2];
            rotation.y = speeds.Speeds[5][2];
            rotation.z = speeds.Speeds[6][2];
        }
    }

    // src: PC_PDB_2019 0x1424eb330
    float NormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC)
    {
        const float speed = NormalizeSpeed(afCurrentSpeedC, arCurrentMaxSpeedsC);
        NiPoint3 rotation;
        GetMaxRotationSpeedFromNormalizedSpeed(speed, arCurrentMaxSpeedsC, rotation);
        return afAccelerationC / rotation.z;
    }
}
}   // namespace ns_MovementUtils_NormalizeAngleAcceleration

// @f4 0x1424eb3e0  bspathfinding/MovementUtils.cpp:703
namespace ns_MovementUtils_DenormalizeAngleAcceleration {
namespace Movement
{
    struct MaxSpeeds { float Speeds[7][4]; };
}

namespace MovementUtils
{
    inline float NormalizeSpeed(float speed, const Movement::MaxSpeeds& maxSpeeds)
    {
        const float walk = maxSpeeds.Speeds[2][1];
        const float run = maxSpeeds.Speeds[2][2];
        float result = 0.0f;
        if (speed <= walk)
        {
            result = walk > 0.0f ? speed / walk : 0.0f;
        }
        else if (speed >= run)
        {
            result = run > 0.0f ? speed / run + 1.0f : 0.0f;
        }
        else
        {
            const float range = run - walk;
            result = range > 0.0f ? (speed - walk) / range + 1.0f : walk;
        }
        return result;
    }

    inline void GetMaxRotationSpeedFromNormalizedSpeed(float normalized, const Movement::MaxSpeeds& speeds, NiPoint3& rotation)
    {
        if (normalized <= 1.0f)
        {
            rotation.x = speeds.Speeds[4][1];
            rotation.y = speeds.Speeds[5][1];
            rotation.z = speeds.Speeds[6][1];
        }
        else if (normalized <= 2.0f)
        {
            const float walk = 2.0f - normalized;
            const float run = normalized - 1.0f;
            rotation.x = walk * speeds.Speeds[4][1] + run * speeds.Speeds[4][2];
            rotation.y = walk * speeds.Speeds[5][1] + run * speeds.Speeds[5][2];
            rotation.z = walk * speeds.Speeds[6][1] + run * speeds.Speeds[6][2];
        }
        else
        {
            rotation.x = speeds.Speeds[4][2];
            rotation.y = speeds.Speeds[5][2];
            rotation.z = speeds.Speeds[6][2];
        }
    }

    // src: PC_PDB_2019 0x1424eb3e0
    float DenormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds& arCurrentMaxSpeedsC)
    {
        const float speed = NormalizeSpeed(afCurrentSpeedC, arCurrentMaxSpeedsC);
        NiPoint3 rotation;
        GetMaxRotationSpeedFromNormalizedSpeed(speed, arCurrentMaxSpeedsC, rotation);
        return rotation.z * afAccelerationC;
    }
}
}   // namespace ns_MovementUtils_DenormalizeAngleAcceleration

// @f4 0x1424eb490  bspathfinding/MovementUtils.cpp:764
namespace ns_MovementUtils_DampenMovementVector {
struct NiPoint3 {
  float x, y, z;

  NiPoint3 operator*(float scale) const {
    NiPoint3 v = {x * scale, y * scale, z * scale};
    return v;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 v = {x - p.x, y - p.y, z - p.z};
    return v;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float length() const { return sqrtf(dot(*this)); }
};

struct NiPoint3A {
  union {
    __m128 packed;
    struct {
      float x, y, z, w;
    };
  };
};
struct __declspec(align(16)) BasisRow : NiPoint3 {};
struct MovementBasis {
  BasisRow right, forward, up;
};
void MovementUtils_ComputeRotationFromEulerAngles(float yaw, float pitch, float roll, MovementBasis &basis);
extern const NiPoint3 NiPoint3_ZERO;

struct MovementVector {
  NiPoint3A angles;
  float fSpeed;

  NiPoint3 velocity() const {
    if (fSpeed > 0) {
      MovementBasis basis;
      MovementUtils_ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, basis);
      NiPoint3 forward = basis.forward;
      return forward * fSpeed;
    }
    return NiPoint3_ZERO;
  }
};

void MovementUtils_DampenMovementVector(const MovementVector &arCurrentVel, const MovementVector &arTargetVel,
                   float afAcceleration, float afDeceleration, float afTimeDelta,
                   MovementVector &arOutVel) {
  NiPoint3 from = arCurrentVel.velocity();
  NiPoint3 to = arTargetVel.velocity();
  NiPoint3 change = to - from;
  bool speedingUp =
      (arCurrentVel.fSpeed == 0 || (arTargetVel.fSpeed > 0 && from.dot(to) > 0)) &&
      arTargetVel.fSpeed > arCurrentVel.fSpeed;
  float limit = (speedingUp ? afAcceleration : afDeceleration) * afTimeDelta;
  float length = change.length();
  if (length > limit) {
    change *= 1.0f / length;
    change *= limit;
    change += from;
    // The limited velocity determines the output angles and speed.
    arOutVel.angles.x =
        -atan2f(change.z, sqrtf(change.x * change.x + change.y * change.y));
    arOutVel.angles.y = 0;
    arOutVel.angles.z = atan2f(change.x, change.y);
    arOutVel.fSpeed = change.length();
  } else {
    arOutVel.angles.packed = arTargetVel.angles.packed;
    arOutVel.fSpeed = arTargetVel.fSpeed;
  }
}
}   // namespace ns_MovementUtils_DampenMovementVector

// @f4 0x1424eb720  bspathfinding/MovementUtils.cpp:830
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementUtils_DampenMovementVector_NiPoint3 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;
extern const float real_3f800000;

class __declspec(align(16)) MovementVector {
public:
  NiPoint3A EulerAngles;
  float fSpeed;
  void setYaw(float yaw) {
    EulerAngles.y = 0;
    EulerAngles.z = yaw;
  }
};

extern void MovementUtils_ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3 &arOutRotation);
extern unsigned int VelocityObstacle_Utilities_RaySphereIntersection(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd,
                                  const NiPoint3 &arSphereCenter, float afSphereRadius,
                                  float &arfRetTOI, float &arfRetTOE);
extern bool BSNavmeshMath_LineSegmentToLine2DIntersection(const NiPoint3 &arSegment1, const NiPoint3 &arSegment2,
                          const NiPoint3 &arLine1, const NiPoint3 &arLine2,
                          float &arfReturnParameter);
extern void MovementUtils_WrapEulerAngleVector(NiPoint3A &arAngleVector);

static inline float vectorLength(__m128 vector) {
  __m128 sq = _mm_mul_ps(vector, vector);
  __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  sq = _mm_add_ss(sq, zy);
  __m128 root = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_cvtss_f32(_mm_and_ps(root, _mm_cmpneq_ps(root, DirectX_g_XMInfinity)));
}

static inline NiPoint3 velocity(const MovementVector &motion) {
  if (motion.fSpeed > 0.0f) {
    NiMatrix3 basis;
    MovementUtils_ComputeRotationFromEulerAngles(motion.EulerAngles.z, motion.EulerAngles.x, motion.EulerAngles.y, basis);
    return NiPoint3(basis.m_pEntry[1].v.x, basis.m_pEntry[1].v.y, basis.m_pEntry[1].v.z) *
           motion.fSpeed;
  }
  return NiPoint3::ZERO;
}

static inline float clampTurn(float value, float low, float high) {
  if (value > high)
    return high;
  if (value < low)
    return low;
  return value;
}
static inline void acceptHit(float &fraction, float hit) {
  if (hit >= 0 && hit < fraction)
    fraction = hit;
}
static inline NiPoint3 direction(float a) { return NiPoint3(cosf(a), sinf(a), 0); }

namespace MovementUtils {
// src: PC_PDB_2019 0x1424eb720
void DampenMovementVector(const MovementVector &arCurrentVel, const MovementVector &arTargetVel,
                          float afAcceleration, float afDeceleration,
                          const NiPoint3 &arMaxRotationSpeed, float afTimeDelta,
                          MovementVector &arOutVel) {
  NiPoint3 currentVel = velocity(arCurrentVel);
  float currentSpeed = arCurrentVel.fSpeed;
  NiPoint3 targetVel = velocity(arTargetVel);
  float maximumSpeed = currentSpeed + afAcceleration * afTimeDelta;
  float minimumSpeed = currentSpeed - afDeceleration * afTimeDelta;
  if (minimumSpeed < 0)
    minimumSpeed = 0;
  float speedFraction = 1.0f;
  {
    // Intersect the velocity segment with both speed limits.
    float fintersectionAccelTemp1 = FLT_MAX, fintersectionAccelTemp2 = FLT_MAX;
    if (minimumSpeed > 0) {
      VelocityObstacle_Utilities_RaySphereIntersection(currentVel, targetVel, NiPoint3::ZERO, minimumSpeed, fintersectionAccelTemp1,
                    fintersectionAccelTemp2);
      acceptHit(speedFraction, fintersectionAccelTemp1);
      acceptHit(speedFraction, fintersectionAccelTemp2);
    }
    VelocityObstacle_Utilities_RaySphereIntersection(currentVel, targetVel, NiPoint3::ZERO, maximumSpeed, fintersectionAccelTemp1,
                  fintersectionAccelTemp2);
    acceptHit(speedFraction, fintersectionAccelTemp1);
    acceptHit(speedFraction, fintersectionAccelTemp2);
  }
  const NiPoint3 fromPlanar(currentVel.x, currentVel.y, 0);
  float planar = fromPlanar.XYLength();
  float headingFraction = speedFraction;
  if (fabsf(planar) >= real_3f800000) {
    float fintersectionYawTemp = FLT_MAX;
    float yaw = arCurrentVel.EulerAngles.z;
    NiPoint3 startDir = direction(yaw);
    NiPoint3A currentVelXY(NiPoint3(startDir.x * planar, startDir.y * planar, 0));
    float goalPlanar = targetVel.XYLength();
    NiPoint3 targetVelXY = direction(arTargetVel.EulerAngles.z);
    targetVelXY.x *= goalPlanar;
    targetVelXY.y *= goalPlanar;
    // Bound horizontal turning over this time step.
    float turn = afTimeDelta * arMaxRotationSpeed.z;
    NiPoint3 leftAxis = direction(yaw - turn);
    NiPoint3 rightAxis = direction(yaw + turn);
    NiPoint3A leftMax(NiPoint3(leftAxis.x * maximumSpeed, leftAxis.y * maximumSpeed, 0));
    NiPoint3A rightMax(NiPoint3(rightAxis.x * maximumSpeed, rightAxis.y * maximumSpeed, 0));
    BSNavmeshMath_LineSegmentToLine2DIntersection(currentVelXY, targetVelXY, NiPoint3::ZERO, leftMax, fintersectionYawTemp);
    acceptHit(headingFraction, fintersectionYawTemp);
    BSNavmeshMath_LineSegmentToLine2DIntersection(currentVelXY, targetVelXY, NiPoint3::ZERO, rightMax, fintersectionYawTemp);
    acceptHit(headingFraction, fintersectionYawTemp);
  }
  NiPoint3 change = targetVel - currentVel;
  float planarFraction = speedFraction;
  acceptHit(planarFraction, headingFraction);
  NiPoint3 finalVelocity;
  finalVelocity.x = currentVel.x + change.x * planarFraction;
  finalVelocity.y = currentVel.y + change.y * planarFraction;
  finalVelocity.z = currentVel.z + change.z * speedFraction;
  float horizontal = finalVelocity.XYLength();
  __declspec(align(16)) NiPoint3A newMovementVector(finalVelocity);
  if (vectorLength(_mm_load_ps(&newMovementVector.x)) < 0.1f) {
    __declspec(align(16)) NiPoint3A deltaAngles =
        arTargetVel.EulerAngles - arCurrentVel.EulerAngles;
    if (fabsf(horizontal) <= 0.001f)
      deltaAngles.z = 0;
    if (fabsf(finalVelocity.z) <= 0.001f)
      deltaAngles.x = 0;
    MovementUtils_WrapEulerAngleVector(deltaAngles);
    NiPoint3 limits = arMaxRotationSpeed * afTimeDelta;
    deltaAngles.x = clampTurn(deltaAngles.x, -limits.x, limits.x);
    deltaAngles.y = clampTurn(deltaAngles.y, -limits.y, limits.y);
    deltaAngles.z = clampTurn(deltaAngles.z, -limits.z, limits.z);
    float speed = vectorLength(_mm_load_ps(&newMovementVector.x));
    NiPoint3A next(_mm_add_ps(_mm_load_ps(&deltaAngles.x), arCurrentVel.EulerAngles));
    arOutVel.EulerAngles = NiPoint3(next.x, next.y, next.z);
    arOutVel.fSpeed = speed;
  } else {
    float speed = vectorLength(_mm_load_ps(&newMovementVector.x));
    arOutVel.EulerAngles.x = -atan2f(finalVelocity.z, horizontal);
    arOutVel.EulerAngles.y = 0;
    arOutVel.EulerAngles.z = atan2f(finalVelocity.x, finalVelocity.y);
    arOutVel.fSpeed = speed;
    if (fabsf(horizontal) <= 0.001f) {
      arOutVel.setYaw(arCurrentVel.EulerAngles.z);
    }
    if (fabsf(finalVelocity.z) <= 0.001f) {
      arOutVel.EulerAngles.x = arCurrentVel.EulerAngles.x;
      arOutVel.EulerAngles.y = 0;
    }
  }
}
} // namespace MovementUtils
}   // namespace ns_MovementUtils_DampenMovementVector_NiPoint3
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424ebeb0  bspathfinding/MovementUtils.cpp:927
namespace ns_MovementUtils_ComputeSpeedToReachMaxSpeedOnCurveAtDistance {
// src: PC_PDB_2019 0x1424ebeb0
namespace MovementUtils
{
float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float aCurrentRotationSpeedC, float aRotationAccelerationC, float aMaxRotationSpeedC, float aDistanceC, float aYawDifferenceC)
{
	float time = 0.0f;
	float dist = fabsf(aYawDifferenceC);
	if (aRotationAccelerationC > 0.0f)
	{
		float speed = aCurrentRotationSpeedC;
		if (aCurrentRotationSpeedC * aYawDifferenceC < 0.0f)
		{
			float s = fabsf(aCurrentRotationSpeedC);
			time = fabsf(-s) / aRotationAccelerationC;
			dist += (s + (0.0f - s) * 0.5f) * time;
			speed = 0.0f;
		}
		speed = fabsf(speed);
		float inv = 1.0f / aRotationAccelerationC;
		float dv = aMaxRotationSpeedC - speed;
		float t2 = fabsf(dv) * inv;
		float d2 = (speed + dv * 0.5f) * t2;
		if (d2 > dist)
		{
			time = (sqrtf(aRotationAccelerationC * 2.0f * dist + speed * speed) - speed) * inv;
		}
		else
		{
			time += (dist - d2) / aMaxRotationSpeedC + t2;
		}
	}
	if (time > 0.0f)
	{
		return aDistanceC / time;
	}
	return FLT_MAX;
}
}
}   // namespace ns_MovementUtils_ComputeSpeedToReachMaxSpeedOnCurveAtDistance

// @f4 0x1424ebff0  bspathfinding/MovementUtils.cpp:984
float MovementUtils_QuadraticSmoothing(float position, float velocity, float targetPosition,
                    float targetVelocity, float dt, float acceleration,
                    float maxSpeed, float positionTolerance, float velocityTolerance)
{
    float distance = targetPosition - position;
    float velocityChange = targetVelocity - velocity;
    float newVelocity = targetVelocity;
    if (fabsf(distance) >= positionTolerance || fabsf(velocityChange) >= velocityTolerance) {
        float travel = distance * acceleration;
        float kinetic = velocityChange * velocityChange * 0.5f;
        float signedAcceleration = acceleration;
        float limit = dt * acceleration;
        if (travel < -kinetic) {
            travel *= -1.0f;
            signedAcceleration = -acceleration;
        }
        float radicand = kinetic + travel;
        if (radicand > velocityTolerance * velocityTolerance * velocityTolerance) {
            float brakeTime = sqrtf(radicand) / acceleration;
            float switchTime = velocityChange / signedAcceleration + brakeTime;
            float change;
            if (dt > switchTime) {
                if (dt > switchTime + brakeTime)
                    change = distance / dt + velocityChange;
                else
                    change = (2.0f * switchTime - switchTime * switchTime / dt - 0.5f * dt) * signedAcceleration;
            } else {
                float targetTravel = (switchTime + brakeTime) * targetVelocity + distance;
                float predictedSpeed = signedAcceleration * dt + velocity;
                float step = predictedSpeed * dt;
                float fraction = 1.0f;
                if (fabsf(step / dt) > velocityTolerance) {
                    float inverseStep = 1.0f / step;
                    float switchFraction = (switchTime * signedAcceleration * switchTime * 0.5f + switchTime * velocity) * inverseStep;
                    if (switchFraction >= 0.0f && switchFraction < fraction)
                        fraction = switchFraction;
                    float targetFraction = inverseStep * targetTravel;
                    if (targetFraction >= 0.0f && targetFraction < fraction)
                        fraction = targetFraction;
                }
                change = (fraction * (velocity + signedAcceleration * dt)) - velocity;
            }
            float lowerLimit = -limit;
            if (change > limit)
                change = limit;
            else if (change < lowerLimit)
                change = lowerLimit;
            newVelocity = change + velocity;
        }
    }
    float minSpeed = -maxSpeed;
    if (newVelocity > maxSpeed)
        newVelocity = maxSpeed;
    else if (newVelocity < minSpeed)
        newVelocity = minSpeed;
    return newVelocity * dt + position;
}
