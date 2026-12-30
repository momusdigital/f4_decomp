// Functions of bspathfinding/BSPathingGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142503660  bspathfinding/BSPathingGoal.cpp:63

struct Target
{
    float BSPathingGoal_GetZAngle(const NiPoint3& point, float fallback) const;

    NiPoint3 position; // 0x00, holds the fixed angle in x for mode 4
    uint8_t  unk0C[0x2F];
    uint8_t  flags;    // 0x3B, bits 2-3 select the mode
};

// The angle from the point towards the target, or the fallback when it has none.
float Target::BSPathingGoal_GetZAngle(const NiPoint3& point, float fallback) const
{
    float result = fallback;
    uint32_t mode = flags & 0xC;
    if (mode != 4)
    {
        if (mode == 8 || mode == 0xC)
        {
            NiPoint3 offset;
            offset.x = position.x - point.x;
            offset.y = position.y - point.y;
            offset.z = position.z - point.z;
            if (offset.x != 0.0f || offset.y != 0.0f)
            {
                result = offset.GetZAngleFromVector();
                if (result > 3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) - 3.14159265f;
                }
                else if (result < -3.14159265f)
                {
                    result = fmodf(result - -3.14159265f, 6.28318531f) + 3.14159265f;
                }
            }
        }
    }
    else
    {
        result = position.x;
    }
    return result;
}

// @f4 0x142503730  bspathfinding/BSPathingGoal.cpp:98
namespace ns_BSPathingGoal_ComputeTargetAngle {
extern float const NI_HALF_PI_BSPathingGoal;
extern float const real_40490fdb;
extern float const real_c0490fdb;
extern float const real_bf800000;
extern float const real_3f800000;

void BSWrap(float&, float, float);

inline void StoreAndWrap(float& target, float value, float lo, float hi) {
    target = value;
    BSWrap(target, lo, hi);
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    float GetZAngleFromVector() const;
    float Length() const { return sqrtf(x*x + y*y + z*z); }
};

class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    struct { char locationData[43]; unsigned char flags; } Location;
    void ComputeTargetAngle(const NiPoint3&, const NiPoint3&, float, NiPoint3&) const;
};

// src: PC_PDB_2019 0x142503730
void BSPathingGoal::ComputeTargetAngle(const NiPoint3& arLocation, const NiPoint3& arEuler, float afLookingHeight, NiPoint3& arRetAngle) const {
    arRetAngle.Set(0, 0, arEuler.z);
    switch (Location.flags & 12) {
    case 4: arRetAngle.z = TargetPoint.x; break;
    case 8:
    case 12: {
        NiPoint3 vec(TargetPoint.x - arLocation.x, TargetPoint.y - arLocation.y,
                     TargetPoint.z - (arLocation.z + afLookingHeight));
        float upper;
        if (vec.x != 0.0f || vec.y != 0.0f) {
            float angle = vec.GetZAngleFromVector();
            float lo = real_c0490fdb;
            upper = real_40490fdb;
            StoreAndWrap(arRetAngle.z, angle, lo, upper);
        } else {
            upper = real_40490fdb;
        }
        if ((Location.flags & 12) == 8) {
            float sine = vec.z / vec.Length();
            float pitch = sine > real_bf800000 ? (sine < real_3f800000 ? asinf(sine) : NI_HALF_PI_BSPathingGoal) : -NI_HALF_PI_BSPathingGoal;
            StoreAndWrap(arRetAngle.x, -pitch, real_c0490fdb, upper);
        }
        break;
    }
    }
}
}   // namespace ns_BSPathingGoal_ComputeTargetAngle

// @f4 0x142503940  bspathfinding/BSPathingGoal.cpp:49
uint32_t BSPathingGoal_SetPointToFace(uint64_t self, uint64_t arPoint, float afTolerance)
{
    *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) & 0xfb);
    *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) | 8);
    const float value81 = 1.17549435e-38f;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arPoint);
    *reinterpret_cast<uint32_t*>(self) = value151;
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arPoint + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x4) = value191;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arPoint + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value251;
    if (!(afTolerance == value81)) {
        *reinterpret_cast<float*>(self + 0xc) = afTolerance;
    }
    return value251;
}
