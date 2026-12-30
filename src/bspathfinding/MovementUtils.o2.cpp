// Functions of bspathfinding/MovementUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "shared/Vector3.h"
#include "NiPoint3A.h"

// @f4 0x1424e9ac0  bspathfinding/MovementUtils.cpp:56
extern float real_40490fdb;     // upper bound of the principal range
extern float real_c0490fdb;     // lower bound
extern float real_40c90fdb;     // full period

// Wraps angle into the principal range, then divides by duration; 0 when duration <= 0.
float MovementUtils_ComputeRotationFromDelta_2(float angle, float duration)
{
    if (duration > 0.0f)
    {
        if (angle > real_40490fdb)
            angle = fmodf(angle - real_c0490fdb, real_40c90fdb) - real_40490fdb;
        else if (!(angle >= real_c0490fdb))
            angle = fmodf(angle - real_c0490fdb, real_40c90fdb) + real_40490fdb;
        return angle / duration;
    }
    return 0.0f;
}

// @f4 0x1424e9b50  bspathfinding/MovementUtils.cpp:72
extern "C" void MovementUtils_ComputeRotationFromEulerAngles(float x, float y, float z, void* out);

extern "C" void MovementUtils_ComputeDirectionFromEulerAngles(const float* src, float* dst)
{
    float x = src[2];
    float y = src[0];
    float z = src[1];
    uint8_t out[0x30];
    MovementUtils_ComputeRotationFromEulerAngles(x, y, z, out);
    float* result = reinterpret_cast<float*>(out + 0x10);
    dst[0] = result[0];
    dst[1] = result[1];
    dst[2] = result[2];
}

// @f4 0x1424e9ba0  bspathfinding/MovementUtils.cpp:86
struct Rotation {
    float entry[3][3];
};

void MovementUtils_ComputeRotationFromDirection(void* object, Rotation* rotation);
void NiMatrix3_ToEulerAnglesZXY(const Rotation* rotation, float* third, float* first, float* second);

// Builds the object's rotation with MovementUtils_ComputeRotationFromDirection and converts it into the three angles of `angles` (NiMatrix3_ToEulerAnglesZXY).
void MovementUtils_ComputeEulerAnglesFromDirection(void* object, float* angles)
{
    Rotation rotation;
    MovementUtils_ComputeRotationFromDirection(object, &rotation);
    NiMatrix3_ToEulerAnglesZXY(&rotation, angles + 2, angles, angles + 1);
}

// @f4 0x1424e9fa0  bspathfinding/MovementUtils.cpp:143
// src: reasoned - atan2f(self[0], self[1])
float MovementUtils_ComputeHeadingFromVector(float* self)
{
    return atan2f(self[0], self[1]);
}

// @f4 0x1424ea160  bspathfinding/MovementUtils.cpp:198
void MovementUtils_ComputeCurrentSpeedForNormalizedDirection_float(void* object, void* context, uint32_t* first, uint32_t* second);

// Calls MovementUtils_ComputeCurrentSpeedForNormalizedDirection_float with two scratch outputs whose values are not used.
void MovementUtils_ComputeCurrentSpeedForNormalizedDirection(void* object, void* context)
{
    uint32_t first;
    uint32_t second;
    MovementUtils_ComputeCurrentSpeedForNormalizedDirection_float(object, context, &first, &second);
}

// @f4 0x1424ea5a0  bspathfinding/MovementUtils.cpp:338
extern const float real_40a00000;  // a float threshold

// Answers whether both values of the first pair (+0x4, +0x8) or both values of the second pair (+0x14, +0x18) reach
// the threshold real_40a00000.
bool MovementUtils_CanStrafe(const float* object)
{
    float limit = real_40a00000;
    return (!(limit > object[1]) && !(limit > object[2])) || (!(limit > object[5]) && !(limit > object[6]));
}

// @f4 0x1424eb130  bspathfinding/MovementUtils.cpp:608
float MovementUtils_DenormalizeSpeed(float afSpeedC, uint64_t arCurrentMaxSpeedsC, uint64_t abSprintingC)
{
    if (!(static_cast<uint8_t>(abSprintingC) == 0)) {
        const float value51 = 1.99000001f;
        if (!(!(afSpeedC >= value51))) {
            const float value141 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x2c);
            return value141;
        } else {
            const float value201 = 1.0f;
            if (!(afSpeedC > value201)) {
                const float value331 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x24);
                return (afSpeedC * value331);
            } else {
                const float value391 = 2.0f;
                if (!(afSpeedC > value391)) {
                    const float value601 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x28);
                    const float value651 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x24);
                    return (((value391 - afSpeedC) * value651) + ((afSpeedC - value201) * value601));
                } else {
                    const float value821 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x28);
                    return ((afSpeedC - value201) * value821);
                }
            }
        }
    } else {
        const float value201 = 1.0f;
        if (!(afSpeedC > value201)) {
            const float value331 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x24);
            return (afSpeedC * value331);
        } else {
            const float value391 = 2.0f;
            if (!(afSpeedC > value391)) {
                const float value601 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x28);
                const float value651 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x24);
                return (((value391 - afSpeedC) * value651) + ((afSpeedC - value201) * value601));
            } else {
                const float value821 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x28);
                return ((afSpeedC - value201) * value821);
            }
        }
    }
}

// @f4 0x1424eb280  bspathfinding/MovementUtils.cpp:651
namespace ns_MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed {
extern float real_3f800000;
extern float real_40000000;

void MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(float afNormalizedSpeedC, uint64_t arCurrentMaxSpeedsC, uint64_t arOutMaxRotationSpeed)
{
    const float value1 = real_3f800000;
    if (!(afNormalizedSpeedC > value1)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x44);
        *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x54);
        *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x64);
        *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed + 0x8) = value6;
        return;
    }
    const float value2 = real_40000000;
    if (!(afNormalizedSpeedC > value2)) {
        const float value3 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x44);
        const float value4 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x48);
        *reinterpret_cast<float*>(arOutMaxRotationSpeed) = (((afNormalizedSpeedC - value1) * value4) + ((value2 - afNormalizedSpeedC) * value3));
        const float value6 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x58);
        const float value7 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x54);
        *reinterpret_cast<float*>(arOutMaxRotationSpeed + 0x4) = (((afNormalizedSpeedC - value1) * value6) + ((value2 - afNormalizedSpeedC) * value7));
        const float value9 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x68);
        const float value10 = *reinterpret_cast<const float*>(arCurrentMaxSpeedsC + 0x64);
        *reinterpret_cast<float*>(arOutMaxRotationSpeed + 0x8) = (((afNormalizedSpeedC - value1) * value9) + ((value2 - afNormalizedSpeedC) * value10));
        return;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x48);
    *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x58);
    *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed + 0x4) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arCurrentMaxSpeedsC + 0x68);
    *reinterpret_cast<uint32_t*>(arOutMaxRotationSpeed + 0x8) = value7;
    return;
}
}   // namespace ns_MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed

// @f4 0x1424eb320  bspathfinding/MovementUtils.cpp:672
struct LocalS { int f00; int f04; int f08; int f0c; int f10; int f14;
                  int f18; int f1c; int f20; int f24; float value28; };
float MovementUtils_DenormalizeAcceleration(float lhs, LocalS* other) { return lhs * other->value28; }

// @f4 0x1424ebe50  bspathfinding/MovementUtils.cpp:914
bool MovementUtils_ComputeTimeAndDistanceToStop(float a, float b, float* outRatio, float* outValue)
{
    float t = -a;
    if (b > 0.0f) {
        float ratio = (t < 0.0f ? -t : t) / b;
        *outRatio = ratio;
        *outValue = (t * 0.5f + a) * ratio;
        return true;
    }
    *outRatio = FLT_MAX;
    *outValue = FLT_MAX;
    return false;
}

// @f4 0x1424ec270  bspathfinding/MovementUtils.cpp:1084
namespace ns_MovementUtils_CalcTimeDeltaAdjustedGain {
extern const float real_3f800000;  // the upper limit
extern const float real_41f00000;  // a scale factor

// Returns the product of the two values and the scale real_41f00000, clamped to [0, real_3f800000].
float MovementUtils_CalcTimeDeltaAdjustedGain(float afGain, float afTimeStep)
{
    float value = afGain * afTimeStep * real_41f00000;
    if (value > real_3f800000) {
        return real_3f800000;
    }
    if (value >= 0.0f) {
        return value;
    }
    return 0.0f;
}
}   // namespace ns_MovementUtils_CalcTimeDeltaAdjustedGain

// @f4 0x1424ec2a0  bspathfinding/MovementUtils.cpp:1097
// Linear interpolation from start to end by t.
float MovementUtils_InterpolateValue(float start, float end, float t)
{
    return (end - start) * t + start;
}

// @f4 0x1424ec2c0  bspathfinding/MovementUtils.cpp:1107
void MovementUtils_InterpolateVector(const Vector3& start, const Vector3& end, float weight, Vector3* result)
{
    result->x = (end.x - start.x) * weight + start.x;
    result->y = (end.y - start.y) * weight + start.y;
    result->z = (end.z - start.z) * weight + start.z;
}

// @f4 0x1424ec310  bspathfinding/MovementUtils.cpp:815
// src: REASONED lowers the stored value only for a nonnegative candidate.
void LowerValueIfNonnegative(float candidate, float* value) {
    if (candidate >= 0.0f) {
        if (candidate >= *value) {
            candidate = *value;
        }
        *value = candidate;
    }
}

// @f4 0x1424ec330  bspathfinding/MovementUtils.h:167
struct Vec3
{
	float x, y, z;
};

static inline float Clamp(float a, float l)
{
	float nl = -l;
	if (a > l)
		return l;
	if (!(a >= nl))
		return nl;
	return a;
}

void MovementUtils_ClampEulerAngleVector(const Vec3* v, const Vec3* limit, Vec3* out)
{
	out->x = Clamp(v->x, limit->x);
	out->y = Clamp(v->y, limit->y);
	out->z = Clamp(v->z, limit->z);
}

// @f4 0x1424ec3c0  bspathfinding/movementtypes.h:165
namespace ns_MovementVector_SetDirectionAndSpeed_float {
extern "C" float atan2f(float, float);


class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1424ec3c0
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirection, float afSpeed) {
    // Q14: The two independent horizontal components are read in y, x order.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const float z = arDirection.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
    fSpeed = afSpeed;
}
}   // namespace ns_MovementVector_SetDirectionAndSpeed_float

// @f4 0x142b397a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementUtils {
extern float DEG_1_MovementUtils;
extern float real_41700000;
extern float DEG_15_MovementUtils;

void init_DEG_15_MovementUtils()
{
	DEG_15_MovementUtils = real_41700000 * DEG_1_MovementUtils;
}
}   // namespace ns_init_DEG_15_MovementUtils

// @f4 0x142b397c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementUtils;
extern float DEG_1_MovementUtils;

void init_DEG_1_MovementUtils()
{
    DEG_1_MovementUtils = DEG_TO_RAD_MovementUtils;
}

// @f4 0x142b397e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementUtils {
extern float DEG_15_MovementUtils;
extern float fMaxAngleToConsiderForwardC_MovementUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementUtils()
{
    fMaxAngleToConsiderForwardC_MovementUtils = DEG_15_MovementUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementUtils

// @f4 0x142b39800  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementUtils;
extern float fSmallAngleS_MovementUtils;

void init_Movement_Constants_fSmallAngleS_MovementUtils()
{
    fSmallAngleS_MovementUtils = DEG_1_MovementUtils;
}

// @f4 0x142b39820  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementUtils {
extern float DEG_1_MovementUtils;
extern float fSmallAngleSpeedS_MovementUtils;

void init_Movement_Constants_fSmallAngleSpeedS_MovementUtils()
{
    fSmallAngleSpeedS_MovementUtils = DEG_1_MovementUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementUtils
